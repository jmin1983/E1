//
// E1MsgAlarmNtf.cpp
//
// Library: E1Message
// Package: E1Message
// Module:  E1Message
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Message.h"
#include "E1MsgAlarmNtf.h"

#include <B1Base/B1Archive.h>

#include <E1Base/E1Consts.h>

using namespace Ella;

E1MsgAlarmNtf::E1MsgAlarmNtf()
    : E1BaseMessageNtf(messageString().copy())
    , _siteWorkerID("SiteWorkerID", E1Consts::ID_INVALID)
    , _serialNumber("SerialNumber", E1Consts::ID_INVALID)
    , _serviceID("ServiceID", E1Consts::SERVICE_ID_INVALID)
    , _code("Code", 0)
    , _reason("Reason", 0)
    , _cleared("Cleared", false)
    , _time("Time", 0)
    , _microsecond("Microsecond", 0)
{
}

E1MsgAlarmNtf::~E1MsgAlarmNtf()
{
}

void E1MsgAlarmNtf::archiveMessage(B1Archive* messageData) const
{
    writeDataToArchive(_siteWorkerID, messageData);
    writeDataToArchive(_serialNumber, messageData);
    writeDataToArchive(_serviceID, messageData);
    writeDataToArchive(_code, messageData);
    writeDataToArchive(_reason, messageData);
    writeDataToArchive(_cleared, messageData);
    writeDataToArchive(_time, messageData);
    writeDataToArchive(_microsecond, messageData);
}

void E1MsgAlarmNtf::unarchiveMessage(const B1Archive& messageData)
{
    readDataFromArchive(messageData, &_siteWorkerID);
    readDataFromArchive(messageData, &_serialNumber);
    readDataFromArchive(messageData, &_serviceID);
    readDataFromArchive(messageData, &_code);
    readDataFromArchive(messageData, &_reason);
    readDataFromArchive(messageData, &_cleared);
    readDataFromArchive(messageData, &_time);
    readDataFromArchive(messageData, &_microsecond);
}

B1String E1MsgAlarmNtf::toString() const
{
    B1String str = E1BaseMessageNtf::toString();
    str.appendf(", site_worker_id[%d]", siteWorkerID());
    str.appendf(", serial_number[%lld]", static_cast<long long>(serialNumber()));
    str.appendf(", service_id[%d]", serviceID());
    str.appendf(", code[%d]", code());
    str.appendf(", reason[%d]", reason());
    str.appendf(", cleared[%d]", isCleared() ? 1 : 0);
    str.appendf(", time[%lld]", static_cast<long long>(time()));
    str.appendf(", microsecond[%d]", microsecond());
    return str;
}
