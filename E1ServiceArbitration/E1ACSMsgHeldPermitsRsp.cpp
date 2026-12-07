//
// E1ACSMsgHeldPermitsRsp.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1ACSMsgHeldPermitsRsp.h"

#include <B1Base/B1Archive.h>
#include <B1Base/B1Archive.hpp>

using namespace Ella;

E1ACSMsgHeldPermitsRsp::E1ACSMsgHeldPermitsRsp()
    : E1BaseMessageRsp(messageString().copy())
    , _permits("Permits", std::vector<E1Permit>())
{
}

E1ACSMsgHeldPermitsRsp::~E1ACSMsgHeldPermitsRsp()
{
}

void E1ACSMsgHeldPermitsRsp::archiveMessage(B1Archive* messageData) const
{
    writeObjectArrayToArchive(_permits, messageData);
}

void E1ACSMsgHeldPermitsRsp::unarchiveMessage(const B1Archive& messageData)
{
    readObjectArrayFromArchive(messageData, &_permits);
}

B1String E1ACSMsgHeldPermitsRsp::toString() const
{
    B1String str = E1BaseMessageRsp::toString();
    str.appendf(", permits_count[%u]", static_cast<uint32>(permits().size()));
    return str;
}
