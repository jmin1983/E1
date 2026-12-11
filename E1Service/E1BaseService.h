//
// E1BaseService.h
//
// Library: E1Service
// Package: E1Service
// Module:  E1Service
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICE_BASE_SERVICE_H
#define _E1SERVICE_BASE_SERVICE_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1Lock.h>
#include <B1Base/B1MainService.h>
#include <B1Redic/B1RedisDirectClientMessageListener.h>
#include <B1Util/B1TimeChecker.h>

#include <E1Base/E1RedisUniqueID.h>

#include <map>
#include <memory>
#include <set>

namespace BnD {
    class B1PerformanceProfiler;
    class B1RedisDirectClient;
}

namespace Ella {
    class E1BaseMessage;
    class E1MsgAlarmClearReq;
    class E1MsgAlarmNtf;
    class E1NotifiableObject;
    class E1ProductIdentifier;
    class E1ServiceInfo;
    //  base of every E1 service that uses the local AS.
    //  no redis time sync: OS clock itself is changed by PSS.
    //  alarms and events go to "AlarmEvent", states to "UpdateState". the service subscribes "<service name>Subscribing" for alarm clear requests,
    //  and "System" for the republish request (the service info and implRepublish()).
    class E1BaseService : public B1MainService
                        , protected B1RedisDirectClientMessageListener {
    public:
        E1BaseService(std::shared_ptr<E1ProductIdentifier> productIdentifier, int32 version, B1String&& buildDate, B1String&& systemName);
        virtual ~E1BaseService();
    private:
        enum CONSTS {
            CONSTS_DISABLE_PERFORMANCE_CHECK = 0,
            CONSTS_PERFORMANCE_CHECK_LOG_INTERVAL = 10 * 60 * 1000,
        };
    private:
        std::shared_ptr<E1ProductIdentifier> _productIdentifier;
        std::shared_ptr<B1PerformanceProfiler> _performanceProfiler;
        std::shared_ptr<B1RedisDirectClient> _redisDirectClient;
        B1TimeChecker _performanceCheckTimer;
        B1TimeChecker _performanceCheckLogTimer;
        E1RedisUniqueID _serialNumberGenerator;
        B1Lock _alarmsLock;
        std::map<int64, std::shared_ptr<E1MsgAlarmNtf> > _alarms;   //  map<serial_number, alarm as published>
        std::shared_ptr<E1ServiceInfo> _serviceInfo;
    private:
        void checkPerformance();
        void publishServiceInfo();
        void publishCurrentAlarms();
        void onAlarmClearReq(const E1MsgAlarmClearReq& req);
        void onRecvMessagePublish(const B1String& channel, const B1String& message) final;
    protected:
        virtual uint32 performanceProfilerInterval() const { return CONSTS_DISABLE_PERFORMANCE_CHECK; } //  return 0 if disable performance_profiler
        virtual std::set<B1String> performanceProfilerDiskPath() { return std::set<B1String>(); }
        virtual auto initializeRedisClient(B1RedisDirectClientMessageListener* messageListener) -> B1RedisDirectClient* = 0;  //  create the client with messageListener.
        virtual std::set<B1String> implSubscribeChannels() const { return std::set<B1String>(); }  //  channels of the product service.
        virtual void implOnRecvMessagePublish(const B1String& channel, const B1String& message) {}
        virtual bool implOnAlarmClearReq(int32 code, int64 serialNumber) { return true; }   //  return false if the alarm can not be cleared now.
        virtual void implRepublish() {}     //  publish the current states of the product again. called on the redis subscribe thread.
        virtual void onCheckPerformance(uint32 pid,
                                        int64 memAvailable, int64 memUsage, int64 memCurrentProcessUsage, int64 memTotal,
                                        int64 vmemUsage, int64 vmemCurrentProcessUsage, int64 vmemTotal,
                                        float64 cpuUsagePercent, float64 cpuTemperature,
                                        const std::map<B1String, std::pair<int64, float64> >& diskUsage) {} //  disk_usage: map<path, pair<capacity, used_percent> >
    protected:
        virtual bool implStart() override;
        virtual bool implWorking() override;
        virtual void implBeforeStop() override; //  calls finalizeRedisSubscribe(). derived class overriding this must call E1BaseService::implBeforeStop().
        virtual void implStop() override;
    protected:
        void finalizeRedisSubscribe();  //  stop redis subscribe and polling: no message callback runs after this. called in implBeforeStop().
    public:
        bool isRedisCanReadWrite() const;
        B1String serviceName() const;
        E1ProductIdentifier* productIdentifier() const { return _productIdentifier.get(); }
        B1RedisDirectClient* redisDirectClient() const { return _redisDirectClient.get(); }
        int64 publishAlarm(int32 code, int32 reason);   //  return the serial number, E1Consts::ID_INVALID if failed.
        bool clearAlarm(int64 serialNumber);
        int64 publishEvent(int32 code, int32 reason);   //  return the serial number, E1Consts::ID_INVALID if failed.
        int64 generateSerialNumber();                   //  for a product event message. E1Consts::ID_INVALID if failed.
        bool publishEventMessage(const E1BaseMessage& ntf); //  product event message: the same channel and order as alarms and events.
        bool publishState(const E1NotifiableObject& state);
        bool requestRepublish();    //  every service of the Worker publishes its current states again.
    public:
        static const B1String& alarmEventChannel();
        static const B1String& stateChannel();
        static const B1String& systemChannel();
        static B1String subscribingChannel(const B1String& serviceName);
    };
}   //  !Ella

#endif  // !_E1SERVICE_BASE_SERVICE_H
