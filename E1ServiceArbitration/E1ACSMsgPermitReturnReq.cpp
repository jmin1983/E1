//
// E1ACSMsgPermitReturnReq.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1ACSMsgPermitReturnReq.h"

#include <B1Base/B1Archive.h>
#include <B1Base/B1Archive.hpp>

using namespace Ella;

E1ACSMsgPermitReturnReq::E1ACSMsgPermitReturnReq()
    : E1BaseMessageReq(messageString().copy())
    , _epoch("Epoch", 0)
    , _permits("Permits", std::vector<E1Permit>())
{
}

E1ACSMsgPermitReturnReq::~E1ACSMsgPermitReturnReq()
{
}

void E1ACSMsgPermitReturnReq::archiveMessage(B1Archive* messageData) const
{
    writeDataToArchive(_epoch, messageData);
    writeObjectArrayToArchive(_permits, messageData);
}

void E1ACSMsgPermitReturnReq::unarchiveMessage(const B1Archive& messageData)
{
    readDataFromArchive(messageData, &_epoch);
    readObjectArrayFromArchive(messageData, &_permits);
}

B1String E1ACSMsgPermitReturnReq::toString() const
{
    B1String str = E1BaseMessageReq::toString();
    str.appendf(", epoch[%d]", epoch());
    str.appendf(", permits_count[%u]", static_cast<uint32>(permits().size()));
    return str;
}
