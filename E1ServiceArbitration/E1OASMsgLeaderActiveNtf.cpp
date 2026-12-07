//
// E1OASMsgLeaderActiveNtf.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1OASMsgLeaderActiveNtf.h"

#include <B1Base/B1Archive.h>

using namespace Ella;

E1OASMsgLeaderActiveNtf::E1OASMsgLeaderActiveNtf()
    : E1BaseMessageNtf(messageString().copy())
    , _epoch("Epoch", 0)
{
}

E1OASMsgLeaderActiveNtf::~E1OASMsgLeaderActiveNtf()
{
}

void E1OASMsgLeaderActiveNtf::archiveMessage(B1Archive* messageData) const
{
    writeDataToArchive(_epoch, messageData);
}

void E1OASMsgLeaderActiveNtf::unarchiveMessage(const B1Archive& messageData)
{
    readDataFromArchive(messageData, &_epoch);
}

B1String E1OASMsgLeaderActiveNtf::toString() const
{
    B1String str = E1BaseMessageNtf::toString();
    str.appendf(", epoch[%d]", epoch());
    return str;
}
