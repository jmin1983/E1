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

#include <B1Base/B1MainService.h>
#include <B1Util/B1TimeChecker.h>

#include <set>

namespace BnD {
    class B1PerformanceProfiler;
    class B1RedisDirectClient;
}

namespace Ella {
    class E1ProductIdentifier;
    //  base of every E1 service that uses the local AS.
    //  no redis time sync: OS clock itself is changed by PSS.
    class E1BaseService : public B1MainService {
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
    private:
        void checkPerformance();
    protected:
        virtual uint32 performanceProfilerInterval() const { return CONSTS_DISABLE_PERFORMANCE_CHECK; } //  return 0 if disable performance_profiler
        virtual std::set<B1String> performanceProfilerDiskPath() { return std::set<B1String>(); }
        virtual auto initializeRedisClient() -> B1RedisDirectClient* = 0;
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
    };
}   //  !Ella

#endif  // !_E1SERVICE_BASE_SERVICE_H
