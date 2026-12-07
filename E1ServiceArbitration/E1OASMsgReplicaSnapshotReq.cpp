//
// E1OASMsgReplicaSnapshotReq.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1OASMsgReplicaSnapshotReq.h"

#include <B1Base/B1Archive.h>
#include <B1Base/B1Archive.hpp>

#include <tuple>

using namespace Ella;

E1OASMsgReplicaSnapshotReq::E1OASMsgReplicaSnapshotReq()
    : E1BaseMessageReq(messageString().copy())
    , _epoch("Epoch", 0)
    , _replicationNumber("ReplicationNumber", 0)
    , _operatorState(std::piecewise_construct, std::forward_as_tuple("OperatorState"), std::forward_as_tuple())
    , _heldPermits("HeldPermits", std::vector<E1HeldPermits>())
{
}

E1OASMsgReplicaSnapshotReq::~E1OASMsgReplicaSnapshotReq()
{
}

void E1OASMsgReplicaSnapshotReq::archiveMessage(B1Archive* messageData) const
{
    writeDataToArchive(_epoch, messageData);
    writeDataToArchive(_replicationNumber, messageData);
    writeDataToArchive(_operatorState, messageData);
    writeObjectArrayToArchive(_heldPermits, messageData);
}

void E1OASMsgReplicaSnapshotReq::unarchiveMessage(const B1Archive& messageData)
{
    readDataFromArchive(messageData, &_epoch);
    readDataFromArchive(messageData, &_replicationNumber);
    readDataFromArchive(messageData, &_operatorState);
    readObjectArrayFromArchive(messageData, &_heldPermits);
}

B1String E1OASMsgReplicaSnapshotReq::toString() const
{
    B1String str = E1BaseMessageReq::toString();
    str.appendf(", epoch[%d]", epoch());
    str.appendf(", replication_number[%d]", replicationNumber());
    str.appendf(", held_permits_count[%u]", static_cast<uint32>(heldPermits().size()));
    return str;
}

void E1OASMsgReplicaSnapshotReq::setOperatorState(const E1OperatorState& value)
{
    B1Archive archive;
    archive.fromObject(value);
    archive.toObject(&_operatorState.second);
}
