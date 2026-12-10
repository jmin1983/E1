//
// E1RedisUniqueID.h
//
// Library: E1Base
// Package: E1Base
// Module:  E1Base
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1BASE_REDIS_UNIQUE_ID_H
#define _E1BASE_REDIS_UNIQUE_ID_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1UniqueID.h>

namespace BnD {
    class B1RedisDirectClient;
}

namespace Ella {
    //  unique in the site: SiteWorkerID(5 digits) + ServiceID(4 digits) + counter(9 digits). ex. 12_0004_000000123.
    //  the last value is kept in the local AS ("SerialNumber:<service name>").
    class E1RedisUniqueID : public B1UniqueID {
    public:
        E1RedisUniqueID();
        virtual ~E1RedisUniqueID();
    private:
        B1RedisDirectClient* _redisDirectClient;
        B1String _redisKey;
    protected:
        bool implReadLastID(int64* lastID) final;
        bool implWriteLastID(int64 lastID) final;
    public:
        bool initialize(B1RedisDirectClient* redisDirectClient, int32 siteWorkerID, int32 serviceID, const B1String& serviceName);  //  siteWorkerID: 0 if not registered yet.
    };
}   //  !Ella

#endif  // !_E1BASE_REDIS_UNIQUE_ID_H
