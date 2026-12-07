//
// E1OASMsgSiteInfoRsp.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1OASMsgSiteInfoRsp.h"

#include <B1Base/B1Archive.h>

using namespace Ella;

E1OASMsgSiteInfoRsp::E1OASMsgSiteInfoRsp()
    : E1BaseMessageRsp(messageString().copy())
    , _name("Name", "")
    , _version("Version", 0)
{
}

E1OASMsgSiteInfoRsp::~E1OASMsgSiteInfoRsp()
{
}

void E1OASMsgSiteInfoRsp::archiveMessage(B1Archive* messageData) const
{
    writeDataToArchive(_name, messageData);
    writeDataToArchive(_version, messageData);
}

void E1OASMsgSiteInfoRsp::unarchiveMessage(const B1Archive& messageData)
{
    readDataFromArchive(messageData, &_name);
    readDataFromArchive(messageData, &_version);
}

B1String E1OASMsgSiteInfoRsp::toString() const
{
    B1String str = E1BaseMessageRsp::toString();
    str.appendf(", name[%s]", name().cString());
    str.appendf(", version[%d]", version());
    return str;
}
