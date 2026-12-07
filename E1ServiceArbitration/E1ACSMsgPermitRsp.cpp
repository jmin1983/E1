//
// E1ACSMsgPermitRsp.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1ACSMsgPermitRsp.h"

#include <B1Base/B1Archive.h>
#include <B1Base/B1Archive.hpp>

using namespace Ella;

E1ACSMsgPermitRsp::E1ACSMsgPermitRsp()
    : E1BaseMessageRsp(messageString().copy())
    , _permits("Permits", std::vector<E1Permit>())
{
}

E1ACSMsgPermitRsp::~E1ACSMsgPermitRsp()
{
}

void E1ACSMsgPermitRsp::archiveMessage(B1Archive* messageData) const
{
    writeObjectArrayToArchive(_permits, messageData);
}

void E1ACSMsgPermitRsp::unarchiveMessage(const B1Archive& messageData)
{
    readObjectArrayFromArchive(messageData, &_permits);
}

B1String E1ACSMsgPermitRsp::toString() const
{
    B1String str = E1BaseMessageRsp::toString();
    str.appendf(", permits_count[%u]", static_cast<uint32>(permits().size()));
    return str;
}
