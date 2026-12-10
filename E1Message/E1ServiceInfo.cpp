//
// E1ServiceInfo.cpp
//
// Library: E1Message
// Package: E1Message
// Module:  E1Message
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Message.h"
#include "E1ServiceInfo.h"
#include "E1ServiceInfoMsg.h"

#include <B1Base/B1Archive.h>

#include <E1Base/E1Consts.h>

using namespace Ella;

E1ServiceInfo::E1ServiceInfo()
    : B1Object()
    , E1NotifiableObject()
    , E1RedisHashmapObject()
    , _serviceID("ServiceID", E1Consts::SERVICE_ID_INVALID)
    , _buildNum("BuildNum", 0)
    , _startTime("StartTime", 0)
    , _startMicrosecond("StartMicrosecond", 0)
{
}

E1ServiceInfo::~E1ServiceInfo()
{
}

void E1ServiceInfo::archiveTo(B1Archive* archive) const
{
    writeDataToArchive(_serviceID, archive);
    writeDataToArchive(_buildNum, archive);
    writeDataToArchive(_startTime, archive);
    writeDataToArchive(_startMicrosecond, archive);
}

void E1ServiceInfo::unarchiveFrom(const B1Archive& archive)
{
    readDataFromArchive(archive, &_serviceID);
    readDataFromArchive(archive, &_buildNum);
    readDataFromArchive(archive, &_startTime);
    readDataFromArchive(archive, &_startMicrosecond);
}

B1String E1ServiceInfo::redisKey() const
{
    return B1String::formatAs("ServiceInfo:%s", E1Consts::toServiceName(serviceID()));
}

auto E1ServiceInfo::createMessageObject() const -> std::shared_ptr<E1MessageObject>
{
    return std::make_shared<E1ServiceInfoMsg>(this);
}
