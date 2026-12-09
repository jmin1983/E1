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

#include <B1Base/B1SystemUtil.h>
#include <B1Redic/B1RedisDirectClient.h>
#include <B1Util/B1PerformanceProfiler.h>

#include <E1Base/E1ProductIdentifier.h>

using namespace Ella;

E1BaseService::E1BaseService(std::shared_ptr<E1ProductIdentifier> productIdentifier, int32 version, B1String&& buildDate, B1String&& systemName)
    : B1MainService(productIdentifier->serviceID(), version, std::move(buildDate), productIdentifier->serviceName(), std::move(systemName))
    , _productIdentifier(productIdentifier)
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

bool E1BaseService::implStart()
{
    {
        auto redisDirectClient = initializeRedisClient();
        if (nullptr == redisDirectClient) {
            return false;
        }
        _redisDirectClient.reset(redisDirectClient);
    }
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
