//
// E1OGSService.cpp
//
// Library: E1ServiceGateway
// Package: E1ServiceGateway
// Module:  E1ServiceGateway
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceGateway.h"
#include "E1FGSClient.h"
#include "E1OGSMsgSnapshotBeginNtf.h"
#include "E1OGSMsgSnapshotEndNtf.h"
#include "E1OGSService.h"
#include "E1ServiceGatewayMessageAnalyzer.h"

#include <B1Base/B1Archive.h>
#include <B1Base/B1TickUtil.h>
#include <B1Redic/B1RedisDirectClient.h>

#include <E1Base/E1Consts.h>
#include <E1Base/E1ProductIdentifier.h>
#include <E1Message/E1BaseMessage.h>
#include <E1Message/E1MsgAlarmClearReq.h>
#include <E1Message/E1MsgAlarmNtf.h>
#include <E1Network/E1BaseProtocol.h>

using namespace Ella;

E1OGSService::E1OGSService(std::shared_ptr<E1ProductIdentifier> productIdentifier, int32 version, B1String&& buildDate, B1String&& systemName, B1String&& serverAddress)
    : E1BaseService(productIdentifier, version, std::move(buildDate), std::move(systemName))
    , E1BaseClientSessionMessageListener()
    , E1ServiceGatewayMessageAnalyzerListener()
    , _serverAddress(std::move(serverAddress))
    , _analyzer()
    , _fgsClient()
    , _statesLock()
    , _latestStates()
    , _stateSentTicks()
    , _waitingStates()
    , _currentAlarms()
{
}

E1OGSService::~E1OGSService()
{
}

void E1OGSService::forwardAlarmEvent(const B1String& message)
{
    B1Archive archive;
    B1String messageID;
    B1AutoLock al(_statesLock);     //  sent in the lock: an alarm and a snapshot keep their order.
    if (archive.fromString(message) && archive.readData(E1BaseMessage::messageIDKey(), &messageID) && messageID == E1MsgAlarmNtf::messageString()) {
        E1MsgAlarmNtf ntf;
        archive.toObject(&ntf);
        const auto alarmKey = std::make_pair(ntf.serviceID(), ntf.serialNumber());
        if (ntf.isCleared()) {
            _currentAlarms.erase(alarmKey);
        }
        else {
            _currentAlarms[alarmKey] = message.copy();
        }
    }
    _fgsClient->sendTextMessage(CONSTS_FGS_HANDLE_ID, message, true);
}

void E1OGSService::forwardState(const B1String& message)
{
    B1Archive archive;
    B1String messageID;
    if (archive.fromString(message) != true || archive.readData(E1BaseMessage::messageIDKey(), &messageID) != true) {
        B1LOG("invalid state: message[%s]", message.cString());
        return;
    }
    const uint64 now = B1TickUtil::currentTick();
    B1AutoLock al(_statesLock);     //  sent in the lock: a state and a snapshot keep their order.
    _latestStates[messageID.copy()] = message.copy();
    auto sent = _stateSentTicks.find(messageID);
    if (sent != _stateSentTicks.end() && now < sent->second + CONSTS_STATE_MIN_INTERVAL) {
        _waitingStates.insert(messageID.copy());
        return;
    }
    _stateSentTicks[messageID.copy()] = now;
    _waitingStates.erase(messageID);
    _fgsClient->sendTextMessage(CONSTS_FGS_HANDLE_ID, message, false);
}

void E1OGSService::sendWaitingStates()
{
    const uint64 now = B1TickUtil::currentTick();
    B1AutoLock al(_statesLock);
    for (auto itr = _waitingStates.begin(); itr != _waitingStates.end();) {
        auto& sentTick = _stateSentTicks[itr->copy()];
        if (now < sentTick + CONSTS_STATE_MIN_INTERVAL) {
            ++itr;
            continue;
        }
        sentTick = now;
        _fgsClient->sendTextMessage(CONSTS_FGS_HANDLE_ID, _latestStates[itr->copy()], false);
        itr = _waitingStates.erase(itr);
    }
}

void E1OGSService::sendSnapshot()
{
    B1String begin;
    B1String end;
    E1OGSMsgSnapshotBeginNtf().composeToJson(&begin);
    E1OGSMsgSnapshotEndNtf().composeToJson(&end);
    const uint64 now = B1TickUtil::currentTick();
    B1AutoLock al(_statesLock);
    _fgsClient->sendTextMessage(CONSTS_FGS_HANDLE_ID, begin, false);
    for (const auto& alarm : _currentAlarms) {
        _fgsClient->sendTextMessage(CONSTS_FGS_HANDLE_ID, alarm.second, false);
    }
    for (const auto& state : _latestStates) {
        _fgsClient->sendTextMessage(CONSTS_FGS_HANDLE_ID, state.second, false);
        _stateSentTicks[state.first.copy()] = now;
    }
    _fgsClient->sendTextMessage(CONSTS_FGS_HANDLE_ID, end, false);
    _waitingStates.clear();
    B1LOG("snapshot sent: alarms[%u], states[%u]", static_cast<uint32>(_currentAlarms.size()), static_cast<uint32>(_latestStates.size()));
}

void E1OGSService::onClientSessionHelloResult(int32 handleID, int32 result, const B1String& reason)
{
    B1LOG("FGS hello result: result[%d], reason[%s]", result, reason.cString());
    if (E1BaseProtocol::HELLO_RESULT_ACCEPTED == result) {
        sendSnapshot();
    }
}

void E1OGSService::onRecvClientDataTextMessage(int32 handleID, int32 siteWorkerID, B1String&& message)
{
    if (E1MessageAnalyzer::MESSAGE_IGNORED == _analyzer->analyzeMessage(message, siteWorkerID)) {
        implOnRecvServerMessage(message, E1BaseProtocol::REQUEST_NUMBER_NONE);
    }
}

void E1OGSService::onRecvClientDataTextMessageReq(int32 handleID, int32 siteWorkerID, uint32 requestNumber, B1String&& message)
{
    if (E1MessageAnalyzer::MESSAGE_IGNORED == _analyzer->analyzeMessage(message, siteWorkerID, requestNumber)) {
        implOnRecvServerMessage(message, requestNumber);
    }
}

bool E1OGSService::onMessageE1MsgAlarmClearReq(const E1MsgAlarmClearReq& data, int32 siteWorkerID, uint32 requestNumber)
{
    B1String json;
    if (data.composeToJson(&json) != true || publishToService(E1Consts::toServiceName(data.serviceID()), json) != true) {
        B1LOG("pass alarm clear request failed: %s", data.toString().cString());
    }
    return true;
}

std::set<B1String> E1OGSService::implSubscribeChannels() const
{
    std::set<B1String> channels;
    channels.insert(alarmEventChannel().copy());
    channels.insert(stateChannel().copy());
    return channels;
}

void E1OGSService::implOnRecvMessagePublish(const B1String& channel, const B1String& message)
{
    if (channel == alarmEventChannel()) {
        forwardAlarmEvent(message);
    }
    else if (channel == stateChannel()) {
        forwardState(message);
    }
    else if (channel == subscribingChannel(serviceName())) {
        implOnRecvLocalMessage(message);
    }
}

bool E1OGSService::implStart()
{
    _analyzer = std::make_shared<E1ServiceGatewayMessageAnalyzer>(static_cast<E1ServiceGatewayMessageAnalyzerListener*>(this));
    if (_analyzer->initialize() != true) {
        B1LOG("initialize analyzer failed");
        return false;
    }
    _fgsClient = std::make_shared<E1FGSClient>(CONSTS_MAX_ALIVE_COUNT, CONSTS_ALIVE_INTERVAL, static_cast<E1BaseClientSessionMessageListener*>(this));
    _fgsClient->setHello(productIdentifier()->siteWorkerID(), productIdentifier()->workerID().copy(), version());
    if (_fgsClient->initialize() != true) {
        B1LOG("initialize FGS client failed");
        return false;
    }
    if (E1BaseService::implStart() != true) {   //  after the client: messages of the subscribed channels are forwarded from the start.
        return false;
    }
    if (requestRepublish() != true) {   //  the states published before this OGS started are not known.
        B1LOG("request republish failed");
    }
    if (_fgsClient->connect(_serverAddress, E1Consts::PORT_FGS, CONSTS_FGS_HANDLE_ID) != true) {
        B1LOG("connect FGS failed: address[%s], port[%d]: retried by the client", _serverAddress.cString(), E1Consts::PORT_FGS);
    }
    return true;
}

bool E1OGSService::implWorking()
{
    sendWaitingStates();
    return E1BaseService::implWorking();
}

void E1OGSService::implStop()
{
    if (_fgsClient) {
        _fgsClient->finalize();
    }
    if (_analyzer) {
        _analyzer->finalize();
    }
    E1BaseService::implStop();
}

bool E1OGSService::sendMessageRsp(uint32 requestNumber, const E1BaseMessageRsp& message)
{
    return E1BaseClient::SEND_RESULT_SUCCESS == _fgsClient->sendMessageRsp(CONSTS_FGS_HANDLE_ID, requestNumber, message);
}

bool E1OGSService::publishToService(const B1String& serviceName, const B1String& message)
{
    return redisDirectClient() ? redisDirectClient()->publish(subscribingChannel(serviceName), message, false) : false;
}
