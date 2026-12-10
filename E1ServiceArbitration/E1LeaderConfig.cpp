//
// E1LeaderConfig.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1LeaderConfig.h"
#include "E1LeaderConfigMsg.h"

#include <B1Base/B1Archive.h>
#include <B1Base/B1Archive.hpp>

#include <E1Base/E1Consts.h>

using namespace Ella;

E1LeaderConfig::E1LeaderConfig()
    : B1Object()
    , E1NotifiableObject()
    , E1RedisHashmapObject()
    , _version("Version", 0)
    , _epoch("Epoch", 0)
    , _activeSiteWorkerID("ActiveSiteWorkerID", E1Consts::ID_INVALID)
    , _leaders("Leaders", std::vector<E1RegisteredWorker>())
{
}

E1LeaderConfig::~E1LeaderConfig()
{
}

void E1LeaderConfig::archiveTo(B1Archive* archive) const
{
    writeDataToArchive(_version, archive);
    writeDataToArchive(_epoch, archive);
    writeDataToArchive(_activeSiteWorkerID, archive);
    writeObjectArrayToArchive(_leaders, archive);
}

void E1LeaderConfig::unarchiveFrom(const B1Archive& archive)
{
    readDataFromArchive(archive, &_version);
    readDataFromArchive(archive, &_epoch);
    readDataFromArchive(archive, &_activeSiteWorkerID);
    readObjectArrayFromArchive(archive, &_leaders);
}

B1String E1LeaderConfig::redisKey() const
{
    return "System:SiteInfo:LeaderConfig";
}

auto E1LeaderConfig::createMessageObject() const -> std::shared_ptr<E1MessageObject>
{
    return std::make_shared<E1LeaderConfigMsg>(this);
}
