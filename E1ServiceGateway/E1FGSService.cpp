//
// E1FGSService.cpp
//
// Library: E1ServiceGateway
// Package: E1ServiceGateway
// Module:  E1ServiceGateway
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceGateway.h"
#include "E1FGSServer.h"
#include "E1FGSService.h"
#include "E1OGSMsgSnapshotBeginNtf.h"
#include "E1OGSMsgSnapshotEndNtf.h"
#include "E1ServiceGatewayMessageAnalyzer.h"

#include <B1Base/B1Time.h>
#include <B1Redic/B1RedisDirectClient.h>

#include <E1Base/E1Consts.h>
#include <E1Base/E1ProductIdentifier.h>
#include <E1Message/E1MsgAlarmClearRsp.h>
#include <E1Message/E1MsgAlarmNtf.h>
#include <E1Message/E1MsgEventNtf.h>
#include <E1Network/E1BaseProtocol.h>
#include <E1Service/E1RegistrationList.h>

#include <set>
#include <vector>

using namespace Ella;

E1FGSService::E1FGSService(std::shared_ptr<E1ProductIdentifier> productIdentifier, int32 version, B1String&& buildDate, B1String&& systemName)
    : E1BaseService(productIdentifier, version, std::move(buildDate), std::move(systemName))
    , E1BaseServerSessionMessageListener()
    , E1ServiceGatewayMessageAnalyzerListener()
    , _analyzer()
    , _fgsServer()
    , _workerAlarmsLock()
    , _workerAlarms()
    , _snapshotAlarms()
{
}

E1FGSService::~E1FGSService()
{
}

void E1FGSService::onRecvServerDataTextMessage(int32 siteWorkerID, B1String&& message)
{
    if (E1MessageAnalyzer::MESSAGE_IGNORED == _analyzer->analyzeMessage(message, siteWorkerID)) {
        implOnRecvWorkerMessage(siteWorkerID, message, E1BaseProtocol::REQUEST_NUMBER_NONE);
    }
}

void E1FGSService::onRecvServerDataTextMessageReq(int32 siteWorkerID, uint32 requestNumber, B1String&& message)
{
    if (E1MessageAnalyzer::MESSAGE_IGNORED == _analyzer->analyzeMessage(message, siteWorkerID, requestNumber)) {
        implOnRecvWorkerMessage(siteWorkerID, message, requestNumber);
    }
}

void E1FGSService::onServerSessionRequestResult(int32 siteWorkerID, uint32 requestNumber, int32 result, B1String&& response)
{
    implOnWorkerRequestResult(siteWorkerID, requestNumber, result, std::move(response));
}

bool E1FGSService::onMessageE1MsgAlarmNtf(const E1MsgAlarmNtf& data, int32 siteWorkerID, uint32 requestNumber)
{
    const auto alarmKey = std::make_pair(data.serviceID(), data.serialNumber());
    {
        B1AutoLock al(_workerAlarmsLock);
        auto snapshot = _snapshotAlarms.find(siteWorkerID);
        if (snapshot != _snapshotAlarms.end()) {
            snapshot->second.insert(alarmKey);
        }
        auto& alarms = _workerAlarms[siteWorkerID];
        if (data.isCleared()) {
            alarms.erase(alarmKey);
        }
        else if (alarms.find(alarmKey) != alarms.end()) {
            return true;    //  known already: published again by the Worker.
        }
        else {
            auto alarm = std::make_shared<E1MsgAlarmNtf>();
            alarm->setSerialNumber(data.serialNumber());
            alarm->setServiceID(data.serviceID());
            alarm->setCode(data.code());
            alarm->setReason(data.reason());
            alarm->setTime(data.time());
            alarm->setMicrosecond(data.microsecond());
            alarms[alarmKey] = alarm;
        }
    }
    publishWorkerAlarm(data, siteWorkerID, data.isCleared());
    return true;
}

void E1FGSService::publishWorkerAlarm(const E1MsgAlarmNtf& data, int32 siteWorkerID, bool cleared)
{
    E1MsgAlarmNtf ntf;
    ntf.setSiteWorkerID(siteWorkerID);
    ntf.setSerialNumber(data.serialNumber());
    ntf.setServiceID(data.serviceID());
    ntf.setCode(data.code());
    ntf.setReason(data.reason());
    ntf.setCleared(cleared);
    ntf.setTime(data.time());
    ntf.setMicrosecond(data.microsecond());
    if (publishEventMessage(ntf) != true) {
        B1LOG("publish worker alarm failed: %s", ntf.toString().cString());
    }
}

bool E1FGSService::onMessageE1MsgAlarmClearRsp(const E1MsgAlarmClearRsp& data, int32 siteWorkerID, uint32 requestNumber)
{
    E1MsgAlarmClearRsp rsp;
    rsp.setResult(data.result());
    rsp.setSiteWorkerID(siteWorkerID);
    rsp.setSerialNumber(data.serialNumber());
    rsp.setServiceID(data.serviceID());
    if (publishEventMessage(rsp) != true) {
        B1LOG("publish worker alarm clear result failed: %s", rsp.toString().cString());
    }
    return true;
}

bool E1FGSService::onMessageE1MsgEventNtf(const E1MsgEventNtf& data, int32 siteWorkerID, uint32 requestNumber)
{
    E1MsgEventNtf ntf;
    ntf.setSiteWorkerID(siteWorkerID);
    ntf.setSerialNumber(data.serialNumber());
    ntf.setServiceID(data.serviceID());
    ntf.setCode(data.code());
    ntf.setReason(data.reason());
    ntf.setTime(data.time());
    ntf.setMicrosecond(data.microsecond());
    if (publishEventMessage(ntf) != true) {
        B1LOG("publish worker event failed: %s", ntf.toString().cString());
    }
    return true;
}

bool E1FGSService::onMessageE1OGSMsgSnapshotBeginNtf(const E1OGSMsgSnapshotBeginNtf& data, int32 siteWorkerID, uint32 requestNumber)
{
    removeWorkerStates(B1String::formatAs("Worker*:%d", siteWorkerID));
    B1AutoLock al(_workerAlarmsLock);
    _snapshotAlarms[siteWorkerID].clear();
    return true;
}

bool E1FGSService::onMessageE1OGSMsgSnapshotEndNtf(const E1OGSMsgSnapshotEndNtf& data, int32 siteWorkerID, uint32 requestNumber)
{
    std::vector<std::shared_ptr<E1MsgAlarmNtf> > clearedAlarms;    //  not in the snapshot: cleared while the Worker was not connected.
    {
        B1AutoLock al(_workerAlarmsLock);
        auto snapshot = _snapshotAlarms.find(siteWorkerID);
        if (snapshot == _snapshotAlarms.end()) {
            return true;
        }
        auto& alarms = _workerAlarms[siteWorkerID];
        for (auto itr = alarms.begin(); itr != alarms.end();) {
            if (snapshot->second.find(itr->first) == snapshot->second.end()) {
                clearedAlarms.push_back(itr->second);
                itr = alarms.erase(itr);
            }
            else {
                ++itr;
            }
        }
        _snapshotAlarms.erase(snapshot);
    }
    for (const auto& alarm : clearedAlarms) {
        int64 second = 0;
        int32 microsecond = 0;
        B1Time::getCurrentTime(&second, &microsecond);
        alarm->setTime(second);
        alarm->setMicrosecond(microsecond);
        publishWorkerAlarm(*alarm, siteWorkerID, true);
    }
    B1LOG("snapshot received: site_worker_id[%d], alarms cleared[%u]", siteWorkerID, static_cast<uint32>(clearedAlarms.size()));
    return true;
}

void E1FGSService::removeWorkerStates(const B1String& pattern)
{
    std::set<B1String> keys;
    if (redisDirectClient()->scan(pattern, &keys) != true) {
        B1LOG("scan worker states failed: pattern[%s]", pattern.cString());
        return;
    }
    for (const auto& key : keys) {
        redisDirectClient()->del(key);
    }
    B1LOG("worker states removed: pattern[%s], keys[%u]", pattern.cString(), static_cast<uint32>(keys.size()));
}

bool E1FGSService::implStart()
{
    if (E1BaseService::implStart() != true) {
        return false;
    }
    removeWorkerStates("Worker*");
    _analyzer = std::make_shared<E1ServiceGatewayMessageAnalyzer>(static_cast<E1ServiceGatewayMessageAnalyzerListener*>(this));
    if (_analyzer->initialize() != true) {
        B1LOG("initialize analyzer failed");
        return false;
    }
    auto registrationList = std::make_shared<E1RegistrationList>();
    if (registrationList->readFromRedis(redisDirectClient()) != true) {
        B1LOG("no registration list in the AS");
        return false;
    }
    _fgsServer = std::make_shared<E1FGSServer>(CONSTS_MAX_ALIVE_COUNT, CONSTS_ALIVE_INTERVAL, static_cast<E1BaseServerSessionMessageListener*>(this));
    _fgsServer->setHello(productIdentifier()->siteWorkerID());
    _fgsServer->setRegistrationList(registrationList);
    if (_fgsServer->initialize(E1Consts::PORT_FGS) != true) {
        B1LOG("initialize FGS server failed: port[%d]", E1Consts::PORT_FGS);
        return false;
    }
    return true;
}

void E1FGSService::implStop()
{
    if (_fgsServer) {
        _fgsServer->finalize();
    }
    if (_analyzer) {
        _analyzer->finalize();
    }
    E1BaseService::implStop();
}

uint32 E1FGSService::sendMessageReq(int32 siteWorkerID, const E1BaseMessageReq& message, uint32 timeout)
{
    return _fgsServer ? _fgsServer->sendMessageReq(siteWorkerID, message, timeout) : 0;
}

bool E1FGSService::isWorkerConnected(int32 siteWorkerID) const
{
    return _fgsServer ? _fgsServer->containsSiteWorkerID(siteWorkerID) : false;
}
