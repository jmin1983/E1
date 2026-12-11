//
// E1RedisHashmapObject.h
//
// Library: E1Base
// Package: E1Base
// Module:  E1Base
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1BASE_REDIS_HASHMAP_OBJECT_H
#define _E1BASE_REDIS_HASHMAP_OBJECT_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1Object.h>

namespace BnD {
    class B1RedisDirectClient;
}

namespace Ella {
    //  a top-level archive key is a hash field. a sub object or array is stored as JSON text.
    class E1RedisHashmapObject : public virtual B1Object {
    public:
        E1RedisHashmapObject();
        virtual ~E1RedisHashmapObject();
    protected:
        virtual B1String redisKey() const = 0;
        virtual bool isValidToMakeRedisString() const { return true; }
    public:
        bool writeToRedisNow(B1RedisDirectClient* client) const;
        bool writeToRedis(B1RedisDirectClient* client) const;
        bool writeWorkerToRedis(B1RedisDirectClient* client, int32 siteWorkerID) const;    //  server copy of a state received from a Worker: "Worker" + redisKey() + ":<SiteWorkerID>".
        bool readFromRedis(B1RedisDirectClient* client);
    };
}   //  !Ella

#endif  // !_E1BASE_REDIS_HASHMAP_OBJECT_H
