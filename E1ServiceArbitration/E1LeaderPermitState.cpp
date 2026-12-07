//
// E1LeaderPermitState.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1LeaderPermitState.h"

#include <B1Base/B1Archive.h>

using namespace Ella;

E1LeaderPermitState::E1LeaderPermitState()
    : B1Object()
    , E1RedisHashmapObject()
    , _epoch("Epoch", 0)
    , _replicationNumber("ReplicationNumber", 0)
{
}

E1LeaderPermitState::~E1LeaderPermitState()
{
}

void E1LeaderPermitState::archiveTo(B1Archive* archive) const
{
    writeDataToArchive(_epoch, archive);
    writeDataToArchive(_replicationNumber, archive);
}

void E1LeaderPermitState::unarchiveFrom(const B1Archive& archive)
{
    readDataFromArchive(archive, &_epoch);
    readDataFromArchive(archive, &_replicationNumber);
}

B1String E1LeaderPermitState::redisKey() const
{
    return "LeaderPermitState";
}
