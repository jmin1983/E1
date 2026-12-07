//
// E1FASMsgReplicaStateRsp.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1FASMsgReplicaStateRsp.h"

#include <B1Base/B1Archive.h>

using namespace Ella;

E1FASMsgReplicaStateRsp::E1FASMsgReplicaStateRsp()
    : E1BaseMessageRsp(messageString().copy())
    , _epoch("Epoch", 0)
    , _upToDate("UpToDate", false)
    , _replicationNumber("ReplicationNumber", 0)
{
}

E1FASMsgReplicaStateRsp::~E1FASMsgReplicaStateRsp()
{
}

void E1FASMsgReplicaStateRsp::archiveMessage(B1Archive* messageData) const
{
    writeDataToArchive(_epoch, messageData);
    writeDataToArchive(_upToDate, messageData);
    writeDataToArchive(_replicationNumber, messageData);
}

void E1FASMsgReplicaStateRsp::unarchiveMessage(const B1Archive& messageData)
{
    readDataFromArchive(messageData, &_epoch);
    readDataFromArchive(messageData, &_upToDate);
    readDataFromArchive(messageData, &_replicationNumber);
}

B1String E1FASMsgReplicaStateRsp::toString() const
{
    B1String str = E1BaseMessageRsp::toString();
    str.appendf(", epoch[%d]", epoch());
    str.appendf(", up_to_date[%d]", isUpToDate() ? 1 : 0);
    str.appendf(", replication_number[%d]", replicationNumber());
    return str;
}
