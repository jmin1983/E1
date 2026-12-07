//
// E1OASMsgPermitReplicaReq.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1OASMsgPermitReplicaReq.h"

#include <B1Base/B1Archive.h>
#include <B1Base/B1Archive.hpp>

using namespace Ella;

E1OASMsgPermitReplicaReq::E1OASMsgPermitReplicaReq()
    : E1BaseMessageReq(messageString().copy())
    , _epoch("Epoch", 0)
    , _replicationNumber("ReplicationNumber", 0)
    , _workerID("WorkerID", "")
    , _permits("Permits", std::vector<E1Permit>())
{
}

E1OASMsgPermitReplicaReq::~E1OASMsgPermitReplicaReq()
{
}

void E1OASMsgPermitReplicaReq::archiveMessage(B1Archive* messageData) const
{
    writeDataToArchive(_epoch, messageData);
    writeDataToArchive(_replicationNumber, messageData);
    writeDataToArchive(_workerID, messageData);
    writeObjectArrayToArchive(_permits, messageData);
}

void E1OASMsgPermitReplicaReq::unarchiveMessage(const B1Archive& messageData)
{
    readDataFromArchive(messageData, &_epoch);
    readDataFromArchive(messageData, &_replicationNumber);
    readDataFromArchive(messageData, &_workerID);
    readObjectArrayFromArchive(messageData, &_permits);
}

B1String E1OASMsgPermitReplicaReq::toString() const
{
    B1String str = E1BaseMessageReq::toString();
    str.appendf(", epoch[%d]", epoch());
    str.appendf(", replication_number[%d]", replicationNumber());
    str.appendf(", worker_id[%s]", workerID().cString());
    str.appendf(", permits_count[%u]", static_cast<uint32>(permits().size()));
    return str;
}
