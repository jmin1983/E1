//
// E1ACSMsgPermitReq.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1ACSMsgPermitReq.h"

#include <B1Base/B1Archive.h>

using namespace Ella;

E1ACSMsgPermitReq::E1ACSMsgPermitReq()
    : E1BaseMessageReq(messageString().copy())
    , _epoch("Epoch", 0)
    , _resourceIDs("ResourceIDs", std::vector<int32>())
{
}

E1ACSMsgPermitReq::~E1ACSMsgPermitReq()
{
}

void E1ACSMsgPermitReq::archiveMessage(B1Archive* messageData) const
{
    writeDataToArchive(_epoch, messageData);
    writeDataToArchive(_resourceIDs, messageData);
}

void E1ACSMsgPermitReq::unarchiveMessage(const B1Archive& messageData)
{
    readDataFromArchive(messageData, &_epoch);
    readDataFromArchive(messageData, &_resourceIDs);
}

B1String E1ACSMsgPermitReq::toString() const
{
    B1String str = E1BaseMessageReq::toString();
    str.appendf(", epoch[%d]", epoch());
    str.appendf(", resource_ids_count[%u]", static_cast<uint32>(resourceIDs().size()));
    return str;
}
