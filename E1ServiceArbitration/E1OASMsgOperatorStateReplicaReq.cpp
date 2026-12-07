//
// E1OASMsgOperatorStateReplicaReq.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1OASMsgOperatorStateReplicaReq.h"

#include <B1Base/B1Archive.h>

#include <tuple>

using namespace Ella;

E1OASMsgOperatorStateReplicaReq::E1OASMsgOperatorStateReplicaReq()
    : E1BaseMessageReq(messageString().copy())
    , _epoch("Epoch", 0)
    , _replicationNumber("ReplicationNumber", 0)
    , _operatorState(std::piecewise_construct, std::forward_as_tuple("OperatorState"), std::forward_as_tuple())
{
}

E1OASMsgOperatorStateReplicaReq::~E1OASMsgOperatorStateReplicaReq()
{
}

void E1OASMsgOperatorStateReplicaReq::archiveMessage(B1Archive* messageData) const
{
    writeDataToArchive(_epoch, messageData);
    writeDataToArchive(_replicationNumber, messageData);
    writeDataToArchive(_operatorState, messageData);
}

void E1OASMsgOperatorStateReplicaReq::unarchiveMessage(const B1Archive& messageData)
{
    readDataFromArchive(messageData, &_epoch);
    readDataFromArchive(messageData, &_replicationNumber);
    readDataFromArchive(messageData, &_operatorState);
}

B1String E1OASMsgOperatorStateReplicaReq::toString() const
{
    B1String str = E1BaseMessageReq::toString();
    str.appendf(", epoch[%d]", epoch());
    str.appendf(", replication_number[%d]", replicationNumber());
    return str;
}

void E1OASMsgOperatorStateReplicaReq::setOperatorState(const E1OperatorState& value)
{
    B1Archive archive;
    archive.fromObject(value);
    archive.toObject(&_operatorState.second);
}
