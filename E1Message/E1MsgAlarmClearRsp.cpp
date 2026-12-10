//
// E1MsgAlarmClearRsp.cpp
//
// Library: E1Message
// Package: E1Message
// Module:  E1Message
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Message.h"
#include "E1MsgAlarmClearRsp.h"

#include <B1Base/B1Archive.h>

#include <E1Base/E1Consts.h>

using namespace Ella;

E1MsgAlarmClearRsp::E1MsgAlarmClearRsp()
    : E1BaseMessageRsp(messageString().copy())
    , _siteWorkerID("SiteWorkerID", E1Consts::ID_INVALID)
    , _serialNumber("SerialNumber", E1Consts::ID_INVALID)
    , _serviceID("ServiceID", E1Consts::SERVICE_ID_INVALID)
{
}

E1MsgAlarmClearRsp::~E1MsgAlarmClearRsp()
{
}

void E1MsgAlarmClearRsp::archiveMessage(B1Archive* messageData) const
{
    writeDataToArchive(_siteWorkerID, messageData);
    writeDataToArchive(_serialNumber, messageData);
    writeDataToArchive(_serviceID, messageData);
}

void E1MsgAlarmClearRsp::unarchiveMessage(const B1Archive& messageData)
{
    readDataFromArchive(messageData, &_siteWorkerID);
    readDataFromArchive(messageData, &_serialNumber);
    readDataFromArchive(messageData, &_serviceID);
}

B1String E1MsgAlarmClearRsp::toString() const
{
    B1String str = E1BaseMessageRsp::toString();
    str.appendf(", site_worker_id[%d]", siteWorkerID());
    str.appendf(", serial_number[%lld]", static_cast<long long>(serialNumber()));
    str.appendf(", service_id[%d]", serviceID());
    return str;
}
