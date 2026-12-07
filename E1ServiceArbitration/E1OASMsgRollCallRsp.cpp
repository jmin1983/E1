//
// E1OASMsgRollCallRsp.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1OASMsgRollCallRsp.h"

#include <B1Base/B1Archive.h>

using namespace Ella;

E1OASMsgRollCallRsp::E1OASMsgRollCallRsp()
    : E1BaseMessageRsp(messageString().copy())
    , _resourceIDs("ResourceIDs", std::vector<int32>())
{
}

E1OASMsgRollCallRsp::~E1OASMsgRollCallRsp()
{
}

void E1OASMsgRollCallRsp::archiveMessage(B1Archive* messageData) const
{
    writeDataToArchive(_resourceIDs, messageData);
}

void E1OASMsgRollCallRsp::unarchiveMessage(const B1Archive& messageData)
{
    readDataFromArchive(messageData, &_resourceIDs);
}

B1String E1OASMsgRollCallRsp::toString() const
{
    B1String str = E1BaseMessageRsp::toString();
    str.appendf(", resource_ids_count[%u]", static_cast<uint32>(resourceIDs().size()));
    return str;
}
