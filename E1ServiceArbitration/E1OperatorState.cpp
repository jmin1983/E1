//
// E1OperatorState.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1OperatorState.h"
#include "E1OperatorStateMsg.h"

#include <B1Base/B1Archive.h>

using namespace Ella;

E1OperatorState::E1OperatorState()
    : B1Object()
    , E1NotifiableObject()
    , E1RedisHashmapObject()
    , _version("Version", 0)
    , _siteStop("SiteStop", false)
    , _noEntryResourceIDs("NoEntryResourceIDs", std::vector<int32>())
{
}

E1OperatorState::~E1OperatorState()
{
}

void E1OperatorState::archiveTo(B1Archive* archive) const
{
    writeDataToArchive(_version, archive);
    writeDataToArchive(_siteStop, archive);
    writeDataToArchive(_noEntryResourceIDs, archive);
}

void E1OperatorState::unarchiveFrom(const B1Archive& archive)
{
    readDataFromArchive(archive, &_version);
    readDataFromArchive(archive, &_siteStop);
    readDataFromArchive(archive, &_noEntryResourceIDs);
}

B1String E1OperatorState::redisKey() const
{
    return "System:SiteInfo:OperatorState";
}

auto E1OperatorState::createMessageObject() const -> std::shared_ptr<E1MessageObject>
{
    return std::make_shared<E1OperatorStateMsg>(this);
}
