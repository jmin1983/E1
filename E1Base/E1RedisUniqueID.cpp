//
// E1RedisUniqueID.cpp
//
// Library: E1Base
// Package: E1Base
// Module:  E1Base
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Base.h"
#include "E1Consts.h"
#include "E1RedisUniqueID.h"

#include <B1Redic/B1RedisDirectClient.h>

#include <list>
#include <vector>

using namespace Ella;

namespace {
    const int64 SITE_WORKER_ID_UNIT = 10000000000000LL;
    const int64 SERVICE_ID_UNIT = 1000000000LL;
    const int32 SITE_WORKER_ID_MAX = 99999;
    const int32 SERVICE_ID_MAX = 9999;
}

E1RedisUniqueID::E1RedisUniqueID()
    : B1UniqueID()
    , _redisDirectClient(nullptr)
    , _redisKey()
{
}

E1RedisUniqueID::~E1RedisUniqueID()
{
}

bool E1RedisUniqueID::implReadLastID(int64* lastID)
{
    *lastID = E1Consts::ID_INVALID;
    std::vector<B1String> args;
    args.push_back("GET");
    args.push_back(_redisKey.copy());
    std::list<B1String> out;
    if (_redisDirectClient->blockedCommand(args, &out) != true) {
        B1LOG("read last id failed: key[%s]", _redisKey.cString());
        return false;
    }
    if (out.empty() || out.front().isEmpty()) {
        return true;
    }
    try {
        *lastID = out.front().toInt64();
    }
    catch (...) {
        B1LOG("invalid last id: key[%s], value[%s]", _redisKey.cString(), out.front().cString());
        *lastID = E1Consts::ID_INVALID;
    }
    return true;
}

bool E1RedisUniqueID::implWriteLastID(int64 lastID)
{
    std::vector<B1String> args;
    args.push_back("SET");
    args.push_back(_redisKey.copy());
    args.push_back(B1String::formatAs("%lld", lastID));
    return _redisDirectClient->nonBlockedCommand(args, true);
}

bool E1RedisUniqueID::initialize(B1RedisDirectClient* redisDirectClient, int32 siteWorkerID, int32 serviceID, const B1String& serviceName)
{
    if (nullptr == redisDirectClient || E1Consts::isValidID(siteWorkerID) != true || siteWorkerID > SITE_WORKER_ID_MAX || E1Consts::isValidID(serviceID) != true || serviceID > SERVICE_ID_MAX) {
        B1LOG("invalid param: site_worker_id[%d], service_id[%d]", siteWorkerID, serviceID);
        return false;
    }
    _redisDirectClient = redisDirectClient;
    _redisKey = B1String::formatAs("SerialNumber:%s", serviceName.cString());
    const int64 begin = siteWorkerID * SITE_WORKER_ID_UNIT + serviceID * SERVICE_ID_UNIT;
    return initializeID(begin, begin + SERVICE_ID_UNIT);
}
