//
// E1OASMsgStandbyExcludeReq.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1OASMsgStandbyExcludeReq.h"

#include <B1Base/B1Archive.h>

#include <E1Base/E1Consts.h>

using namespace Ella;

E1OASMsgStandbyExcludeReq::E1OASMsgStandbyExcludeReq()
    : E1BaseMessageReq(messageString().copy())
    , _epoch("Epoch", 0)
    , _standbySiteWorkerID("StandbySiteWorkerID", E1Consts::ID_INVALID)
{
}

E1OASMsgStandbyExcludeReq::~E1OASMsgStandbyExcludeReq()
{
}

void E1OASMsgStandbyExcludeReq::archiveMessage(B1Archive* messageData) const
{
    writeDataToArchive(_epoch, messageData);
    writeDataToArchive(_standbySiteWorkerID, messageData);
}

void E1OASMsgStandbyExcludeReq::unarchiveMessage(const B1Archive& messageData)
{
    readDataFromArchive(messageData, &_epoch);
    readDataFromArchive(messageData, &_standbySiteWorkerID);
}

B1String E1OASMsgStandbyExcludeReq::toString() const
{
    B1String str = E1BaseMessageReq::toString();
    str.appendf(", epoch[%d]", epoch());
    str.appendf(", standby_site_worker_id[%d]", standbySiteWorkerID());
    return str;
}
