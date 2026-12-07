//
// E1OASMsgRollCallReq.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1OASMsgRollCallReq.h"

#include <B1Base/B1Archive.h>

using namespace Ella;

E1OASMsgRollCallReq::E1OASMsgRollCallReq()
    : E1BaseMessageReq(messageString().copy())
    , _epoch("Epoch", 0)
{
}

E1OASMsgRollCallReq::~E1OASMsgRollCallReq()
{
}

void E1OASMsgRollCallReq::archiveMessage(B1Archive* messageData) const
{
    writeDataToArchive(_epoch, messageData);
}

void E1OASMsgRollCallReq::unarchiveMessage(const B1Archive& messageData)
{
    readDataFromArchive(messageData, &_epoch);
}

B1String E1OASMsgRollCallReq::toString() const
{
    B1String str = E1BaseMessageReq::toString();
    str.appendf(", epoch[%d]", epoch());
    return str;
}
