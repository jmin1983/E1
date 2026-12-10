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
#include "E1OGSService.h"
#include "E1ServiceGatewayMessageAnalyzer.h"

#include <B1Redic/B1RedisDirectClient.h>

#include <E1Base/E1Consts.h>
#include <E1Base/E1ProductIdentifier.h>
#include <E1Message/E1BaseMessage.h>
#include <E1Message/E1MsgAlarmClearReq.h>

using namespace Ella;

E1OGSService::E1OGSService(std::shared_ptr<E1ProductIdentifier> productIdentifier, int32 version, B1String&& buildDate, B1String&& systemName, B1String&& serverAddress)
    : E1BaseService(productIdentifier, version, std::move(buildDate), std::move(systemName))
    , E1BaseClientSessionMessageListener()
    , E1ServiceGatewayMessageAnalyzerListener()
    , _serverAddress(std::move(serverAddress))
    , _analyzer()
    , _fgsClient()
{
}

E1OGSService::~E1OGSService()
{
}

void E1OGSService::onClientSessionHelloResult(int32 handleID, int32 result, const B1String& reason)
{
    B1LOG("FGS hello result: result[%d], reason[%s]", result, reason.cString());
}

void E1OGSService::onRecvClientDataTextMessage(int32 handleID, int32 siteWorkerID, B1String&& message)
{
    if (E1MessageAnalyzer::MESSAGE_IGNORED == _analyzer->analyzeMessage(message, siteWorkerID)) {
        implOnRecvServerMessage(message, 0);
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
        _fgsClient->sendTextMessage(CONSTS_FGS_HANDLE_ID, message, true);
    }
    else if (channel == stateChannel()) {
        _fgsClient->sendTextMessage(CONSTS_FGS_HANDLE_ID, message, false);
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
    if (_fgsClient->connect(_serverAddress, E1Consts::PORT_FGS, CONSTS_FGS_HANDLE_ID) != true) {
        B1LOG("connect FGS failed: address[%s], port[%d]: retried by the client", _serverAddress.cString(), E1Consts::PORT_FGS);
    }
    return true;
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
