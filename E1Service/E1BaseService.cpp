//
// E1BaseService.cpp
//
// Library: E1Service
// Package: E1Service
// Module:  E1Service
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Service.h"
#include "E1BaseService.h"

#include <B1Base/B1Archive.h>
#include <B1Base/B1SystemUtil.h>
#include <B1Base/B1Time.h>
#include <B1Redic/B1RedisDirectClient.h>
#include <B1Util/B1PerformanceProfiler.h>

#include <E1Base/E1Consts.h>
#include <E1Base/E1ProductIdentifier.h>
#include <E1Message/E1BaseMessage.h>
#include <E1Message/E1MsgAlarmClearReq.h>
#include <E1Message/E1MsgAlarmClearRsp.h>
#include <E1Message/E1MsgAlarmNtf.h>
#include <E1Message/E1MsgEventNtf.h>
#include <E1Message/E1MsgRepublishNtf.h>
#include <E1Message/E1NotifiableObject.h>
#include <E1Message/E1ServiceInfo.h>

#include <vector>

using namespace Ella;

E1BaseService::E1BaseService(std::shared_ptr<E1ProductIdentifier> productIdentifier, int32 version, B1String&& buildDate, B1String&& systemName)
    : B1MainService(productIdentifier->serviceID(), version, std::move(buildDate), productIdentifier->serviceName(), std::move(systemName))
    , B1RedisDirectClientMessageListener()
    , _productIdentifier(productIdentifier)
    , _serialNumberGenerator()
    , _alarmsLock()
    , _alarms()
    , _serviceInfo()
{
}

E1BaseService::~E1BaseService()
{
}

void E1BaseService::checkPerformance()
{
    _performanceProfiler->process();
    std::map<B1String, std::pair<int64, float64> > diskUsage;   //  map<path, pair<capacity, used_percent> >
    const auto diskPath = performanceProfilerDiskPath();
    for (const auto& path : diskPath) {
        diskUsage.emplace(path.copy(), _performanceProfiler->getDiskUsage(path));
    }
    uint32 pid = B1SystemUtil::getCurrentProcessID();
    int64 memAvailable = _performanceProfiler->memAvailable();
    int64 memUsage = _performanceProfiler->memUsage();
    int64 memCurrentProcessUsage = _performanceProfiler->memCurrentProcessUsage();
    int64 memTotal = _performanceProfiler->memTotal();
    int64 vmemUsage = _performanceProfiler->vmemUsage();
    int64 vmemCurrentProcessUsage = _performanceProfiler->vmemCurrentProcessUsage();
    int64 vmemTotal = _performanceProfiler->vmemTotal();
    float64 memUsagePercent = static_cast<float64>(memUsage) * 100 / memTotal;
    float64 vmemUsagePercent = static_cast<float64>(vmemUsage) * 100 / vmemTotal;
    float64 cpuUsagePercent = _performanceProfiler->cpuUsage();
    float64 cpuTemperature = _performanceProfiler->cpuTemperature();
    if (_performanceCheckLogTimer.isTimeover()) {
        B1String msg("performance check: ");
        msg.appendf("version[%d], build_date[%s], pid[%u], cpu_temp[%f], cpu_used[%.02f%%], "
                    "mem_used[%lld/%lld][%f%%], mem_avail[%lld], "
                    "vmem[%lld/%lld][%f%%], self_mem[%lld], self_vmem[%lld]",
            version(), buildDate().cString(), pid, cpuTemperature, cpuUsagePercent,
            memUsage, memTotal, memUsagePercent, memAvailable,
            vmemUsage, vmemTotal, vmemUsagePercent,
            memCurrentProcessUsage, vmemCurrentProcessUsage);
        if (diskUsage.empty() != true) {
            msg.append(", disk_usage");
            for (const auto& diskUsagePair : diskUsage) {
                msg.appendf("[path:%s, capacity:%lldGB, used:%.02f%%]", diskUsagePair.first.cString(), diskUsagePair.second.first / (1024 * 1024 * 1024), diskUsagePair.second.second);
            }
        }
        B1LOG("%s", msg.cString());
    }
    onCheckPerformance(pid, memAvailable, memUsage, memCurrentProcessUsage, memTotal, vmemUsage, vmemCurrentProcessUsage, vmemTotal, cpuUsagePercent, cpuTemperature, diskUsage);
}

void E1BaseService::publishServiceInfo()
{
    if (_serviceInfo) {
        publishState(*_serviceInfo);
    }
}

void E1BaseService::publishCurrentAlarms()
{
    std::vector<std::shared_ptr<E1MsgAlarmNtf> > alarms;
    {
        B1AutoLock al(_alarmsLock);
        for (const auto& alarm : _alarms) {
            alarms.push_back(alarm.second);
        }
    }
    for (const auto& alarm : alarms) {
        B1String json;
        if (alarm->composeToJson(&json) != true || _redisDirectClient->publish(alarmEventChannel(), json, true) != true) {
            B1LOG("publish alarm again failed: serial_number[%lld]", alarm->serialNumber());
        }
    }
}

void E1BaseService::onAlarmClearReq(const E1MsgAlarmClearReq& req)
{
    E1MsgAlarmClearRsp rsp;
    rsp.setSiteWorkerID(req.siteWorkerID());
    rsp.setSerialNumber(req.serialNumber());
    rsp.setServiceID(req.serviceID());
    int32 code = 0;
    bool found = false;
    {
        B1AutoLock al(_alarmsLock);
        auto itr = _alarms.find(req.serialNumber());
        if (itr != _alarms.end()) {
            code = itr->second->code();
            found = true;
        }
    }
    if (found != true) {
        rsp.setResult(E1MsgAlarmClearRsp::RESULT_NO_ALARM);
    }
    else if (implOnAlarmClearReq(code, req.serialNumber()) && clearAlarm(req.serialNumber())) {
        rsp.setResult(E1MsgAlarmClearRsp::RESULT_SUCCESS);
    }
    else {
        rsp.setResult(E1MsgAlarmClearRsp::RESULT_FAILED);
    }
    B1LOG("alarm clear requested: resolved_by[%s], %s", req.resolvedBy().cString(), rsp.toString().cString());
    B1String json;
    if (rsp.composeToJson(&json)) {
        _redisDirectClient->publish(alarmEventChannel(), json, true);
    }
}

void E1BaseService::onRecvMessagePublish(const B1String& channel, const B1String& message)
{
    if (channel == systemChannel()) {
        B1Archive archive;
        B1String messageID;
        if (archive.fromString(message) && archive.readData(E1BaseMessage::messageIDKey(), &messageID) && messageID == E1MsgRepublishNtf::messageString()) {
            B1LOG("republish requested");
            publishServiceInfo();
            publishCurrentAlarms();
            implRepublish();
        }
        return;
    }
    if (channel == subscribingChannel(serviceName())) {
        B1Archive archive;
        B1String messageID;
        if (archive.fromString(message) && archive.readData(E1BaseMessage::messageIDKey(), &messageID) && messageID == E1MsgAlarmClearReq::messageString()) {
            E1MsgAlarmClearReq req;
            archive.toObject(&req);
            if (req.serviceID() == _productIdentifier->serviceID()) {
                onAlarmClearReq(req);
            }
            return;
        }
    }
    implOnRecvMessagePublish(channel, message);
}

bool E1BaseService::implStart()
{
    {
        auto redisDirectClient = initializeRedisClient(this);
        if (nullptr == redisDirectClient) {
            return false;
        }
        _redisDirectClient.reset(redisDirectClient);
    }
    {
        const int32 siteWorkerID = _productIdentifier->isRegistered() ? _productIdentifier->siteWorkerID() : 0;
        if (_serialNumberGenerator.initialize(_redisDirectClient.get(), siteWorkerID, _productIdentifier->serviceID(), serviceName()) != true) {
            B1LOG("initialize serial number failed");
            return false;
        }
    }
    {
        auto info = std::make_shared<E1ServiceInfo>();  //  made before subscribing: read by the subscribe thread.
        info->setServiceID(_productIdentifier->serviceID());
        info->setBuildNum(version());
        int64 second = 0;
        int32 microsecond = 0;
        B1Time::getCurrentTime(&second, &microsecond);
        info->setStartTime(second);
        info->setStartMicrosecond(microsecond);
        _serviceInfo = info;
    }
    {
        auto channels = implSubscribeChannels();
        channels.insert(subscribingChannel(serviceName()));
        channels.insert(systemChannel().copy());
        if (_redisDirectClient->subscribe(std::move(channels)) != true) {
            B1LOG("subscribe failed: subscribed again when the AS is connected");
        }
    }
    publishServiceInfo();
    uint32 perfInterval = performanceProfilerInterval();
    if (CONSTS_DISABLE_PERFORMANCE_CHECK != perfInterval) {
        _performanceProfiler = std::make_shared<B1PerformanceProfiler>();
        if (_performanceProfiler->initialize()) {
            _performanceCheckTimer.start(perfInterval);
            _performanceCheckLogTimer.start(CONSTS_PERFORMANCE_CHECK_LOG_INTERVAL);
        }
        else {
            B1LOG("initialize profiler failed");
            _performanceProfiler->finalize();
            _performanceProfiler.reset();
        }
    }
    return true;
}

bool E1BaseService::implWorking()
{
    if (_performanceCheckTimer.isTimeover()) {
        checkPerformance();
    }
    return true;
}

void E1BaseService::implBeforeStop()
{
    finalizeRedisSubscribe();
}

void E1BaseService::implStop()
{
    if (_performanceProfiler) {
        _performanceProfiler->finalize();
        _performanceProfiler.reset();
    }
    if (_redisDirectClient) {
        finalizeRedisSubscribe();   //  in case implBeforeStop() of derived class did not call E1BaseService::implBeforeStop().
        _redisDirectClient->finalize();
    }
    //  _redisDirectClient is released in destructor.
    //  threads of derived class can call redisDirectClient() until they are finalized. the calls fail after finalize().
}

void E1BaseService::finalizeRedisSubscribe()
{
    if (_redisDirectClient) {
        _redisDirectClient->resetMessageListener(); //  no redis message callback runs after this.
        _redisDirectClient->stopPolling();
        _redisDirectClient->closeSubscribeSession();
    }
}

bool E1BaseService::isRedisCanReadWrite() const
{
    return _redisDirectClient ? _redisDirectClient->isReadSessionConnected() && _redisDirectClient->isWriteSessionConnected() : false;
}

B1String E1BaseService::serviceName() const
{
    return _productIdentifier ? _productIdentifier->serviceName() : "UNKNOWN";
}

int64 E1BaseService::publishAlarm(int32 code, int32 reason)
{
    const int64 serialNumber = _serialNumberGenerator.generateNextID();
    if (E1Consts::isValidID(serialNumber) != true) {
        B1LOG("generate serial number failed: code[%d], reason[%d]", code, reason);
        return E1Consts::ID_INVALID;
    }
    auto alarm = std::make_shared<E1MsgAlarmNtf>();
    E1MsgAlarmNtf& ntf = *alarm;
    ntf.setSiteWorkerID(E1Consts::ID_INVALID);
    ntf.setSerialNumber(serialNumber);
    ntf.setServiceID(_productIdentifier->serviceID());
    ntf.setCode(code);
    ntf.setReason(reason);
    int64 second = 0;
    int32 microsecond = 0;
    B1Time::getCurrentTime(&second, &microsecond);
    ntf.setTime(second);
    ntf.setMicrosecond(microsecond);
    {
        B1AutoLock al(_alarmsLock);
        _alarms[serialNumber] = alarm;
    }
    B1LOG("alarm: %s", ntf.toString().cString());
    B1String json;
    if (ntf.composeToJson(&json) != true || _redisDirectClient->publish(alarmEventChannel(), json, true) != true) {
        B1LOG("publish alarm failed: serial_number[%lld]", serialNumber);
    }
    return serialNumber;
}

bool E1BaseService::clearAlarm(int64 serialNumber)
{
    std::shared_ptr<E1MsgAlarmNtf> alarm;
    {
        B1AutoLock al(_alarmsLock);
        auto itr = _alarms.find(serialNumber);
        if (itr == _alarms.end()) {
            return false;
        }
        alarm = itr->second;
        _alarms.erase(itr);
    }
    E1MsgAlarmNtf ntf;
    ntf.setSiteWorkerID(E1Consts::ID_INVALID);
    ntf.setSerialNumber(serialNumber);
    ntf.setServiceID(_productIdentifier->serviceID());
    ntf.setCode(alarm->code());
    ntf.setReason(alarm->reason());
    ntf.setCleared(true);
    int64 second = 0;
    int32 microsecond = 0;
    B1Time::getCurrentTime(&second, &microsecond);
    ntf.setTime(second);
    ntf.setMicrosecond(microsecond);
    B1LOG("alarm cleared: %s", ntf.toString().cString());
    B1String json;
    if (ntf.composeToJson(&json) != true || _redisDirectClient->publish(alarmEventChannel(), json, true) != true) {
        B1LOG("publish alarm clear failed: serial_number[%lld]", serialNumber);
    }
    return true;
}

int64 E1BaseService::publishEvent(int32 code, int32 reason)
{
    const int64 serialNumber = generateSerialNumber();
    if (E1Consts::isValidID(serialNumber) != true) {
        B1LOG("generate serial number failed: code[%d], reason[%d]", code, reason);
        return E1Consts::ID_INVALID;
    }
    E1MsgEventNtf ntf;
    ntf.setSiteWorkerID(E1Consts::ID_INVALID);
    ntf.setSerialNumber(serialNumber);
    ntf.setServiceID(_productIdentifier->serviceID());
    ntf.setCode(code);
    ntf.setReason(reason);
    int64 second = 0;
    int32 microsecond = 0;
    B1Time::getCurrentTime(&second, &microsecond);
    ntf.setTime(second);
    ntf.setMicrosecond(microsecond);
    if (publishEventMessage(ntf) != true) {
        B1LOG("publish event failed: %s", ntf.toString().cString());
    }
    return serialNumber;
}

int64 E1BaseService::generateSerialNumber()
{
    return _serialNumberGenerator.generateNextID();
}

bool E1BaseService::publishEventMessage(const E1BaseMessage& ntf)
{
    B1String json;
    if (nullptr == _redisDirectClient || ntf.composeToJson(&json) != true) {
        return false;
    }
    return _redisDirectClient->publish(alarmEventChannel(), json, true);
}

bool E1BaseService::publishState(const E1NotifiableObject& state)
{
    return _redisDirectClient ? _redisDirectClient->publish(stateChannel(), state.toMessage(), false) : false;
}

bool E1BaseService::requestRepublish()
{
    B1String json;
    if (E1MsgRepublishNtf().composeToJson(&json) != true) {
        return false;
    }
    return _redisDirectClient ? _redisDirectClient->publish(systemChannel(), json, false) : false;
}

const B1String& E1BaseService::alarmEventChannel()
{
    static const B1String s_channel("AlarmEvent");
    return s_channel;
}

const B1String& E1BaseService::stateChannel()
{
    static const B1String s_channel("UpdateState");
    return s_channel;
}

const B1String& E1BaseService::systemChannel()
{
    static const B1String s_channel("System");
    return s_channel;
}

B1String E1BaseService::subscribingChannel(const B1String& serviceName)
{
    return serviceName + "Subscribing";
}
