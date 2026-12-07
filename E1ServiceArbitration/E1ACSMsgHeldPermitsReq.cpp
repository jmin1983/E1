//
// E1ACSMsgHeldPermitsReq.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1ACSMsgHeldPermitsReq.h"

#include <B1Base/B1Archive.h>

using namespace Ella;

E1ACSMsgHeldPermitsReq::E1ACSMsgHeldPermitsReq()
    : E1BaseMessageReq(messageString().copy())
    , _epoch("Epoch", 0)
{
}

E1ACSMsgHeldPermitsReq::~E1ACSMsgHeldPermitsReq()
{
}

void E1ACSMsgHeldPermitsReq::archiveMessage(B1Archive* messageData) const
{
    writeDataToArchive(_epoch, messageData);
}

void E1ACSMsgHeldPermitsReq::unarchiveMessage(const B1Archive& messageData)
{
    readDataFromArchive(messageData, &_epoch);
}

B1String E1ACSMsgHeldPermitsReq::toString() const
{
    B1String str = E1BaseMessageReq::toString();
    str.appendf(", epoch[%d]", epoch());
    return str;
}
