//
// E1FASMsgEpochReplicaReq.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1FASMsgEpochReplicaReq.h"

#include <B1Base/B1Archive.h>

using namespace Ella;

E1FASMsgEpochReplicaReq::E1FASMsgEpochReplicaReq()
    : E1BaseMessageReq(messageString().copy())
    , _epoch("Epoch", 0)
{
}

E1FASMsgEpochReplicaReq::~E1FASMsgEpochReplicaReq()
{
}

void E1FASMsgEpochReplicaReq::archiveMessage(B1Archive* messageData) const
{
    writeDataToArchive(_epoch, messageData);
}

void E1FASMsgEpochReplicaReq::unarchiveMessage(const B1Archive& messageData)
{
    readDataFromArchive(messageData, &_epoch);
}

B1String E1FASMsgEpochReplicaReq::toString() const
{
    B1String str = E1BaseMessageReq::toString();
    str.appendf(", epoch[%d]", epoch());
    return str;
}
