//
// E1MsgAlarmClearReq.cpp
//
// Library: E1Message
// Package: E1Message
// Module:  E1Message
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Message.h"
#include "E1MsgAlarmClearReq.h"

#include <B1Base/B1Archive.h>

#include <E1Base/E1Consts.h>

using namespace Ella;

E1MsgAlarmClearReq::E1MsgAlarmClearReq()
    : E1BaseMessageReq(messageString().copy())
    , _siteWorkerID("SiteWorkerID", E1Consts::ID_INVALID)
    , _serialNumber("SerialNumber", E1Consts::ID_INVALID)
    , _serviceID("ServiceID", E1Consts::SERVICE_ID_INVALID)
    , _resolvedBy("ResolvedBy", "")
{
}

E1MsgAlarmClearReq::~E1MsgAlarmClearReq()
{
}

void E1MsgAlarmClearReq::archiveMessage(B1Archive* messageData) const
{
    writeDataToArchive(_siteWorkerID, messageData);
    writeDataToArchive(_serialNumber, messageData);
    writeDataToArchive(_serviceID, messageData);
    writeDataToArchive(_resolvedBy, messageData);
}

void E1MsgAlarmClearReq::unarchiveMessage(const B1Archive& messageData)
{
    readDataFromArchive(messageData, &_siteWorkerID);
    readDataFromArchive(messageData, &_serialNumber);
    readDataFromArchive(messageData, &_serviceID);
    readDataFromArchive(messageData, &_resolvedBy);
}

B1String E1MsgAlarmClearReq::toString() const
{
    B1String str = E1BaseMessageReq::toString();
    str.appendf(", site_worker_id[%d]", siteWorkerID());
    str.appendf(", serial_number[%lld]", static_cast<long long>(serialNumber()));
    str.appendf(", service_id[%d]", serviceID());
    str.appendf(", resolved_by[%s]", resolvedBy().cString());
    return str;
}
