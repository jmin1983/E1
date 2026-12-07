//
// E1HeldPermits.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1HeldPermits.h"

#include <B1Base/B1Archive.h>
#include <B1Base/B1Archive.hpp>

using namespace Ella;

E1HeldPermits::E1HeldPermits()
    : B1Object()
    , E1RedisHashmapObject()
    , _workerID("WorkerID", "")
    , _permits("Permits", std::vector<E1Permit>())
{
}

E1HeldPermits::E1HeldPermits(E1HeldPermits&& r) noexcept
    : B1Object()
    , E1RedisHashmapObject()
    , _workerID("WorkerID", std::move(r._workerID.second))
    , _permits("Permits", std::move(r._permits.second))
{
}

E1HeldPermits::~E1HeldPermits()
{
}

void E1HeldPermits::archiveTo(B1Archive* archive) const
{
    writeDataToArchive(_workerID, archive);
    writeObjectArrayToArchive(_permits, archive);
}

void E1HeldPermits::unarchiveFrom(const B1Archive& archive)
{
    readDataFromArchive(archive, &_workerID);
    readObjectArrayFromArchive(archive, &_permits);
}

B1String E1HeldPermits::redisKey() const
{
    return "LeaderPermit:" + _workerID.second;
}

bool E1HeldPermits::isValidToMakeRedisString() const
{
    return _workerID.second.isEmpty() != true;
}
