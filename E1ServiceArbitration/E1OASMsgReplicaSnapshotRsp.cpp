//
// E1OASMsgReplicaSnapshotRsp.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1OASMsgReplicaSnapshotRsp.h"

using namespace Ella;

E1OASMsgReplicaSnapshotRsp::E1OASMsgReplicaSnapshotRsp()
    : E1BaseMessageRsp(messageString().copy())
{
}

E1OASMsgReplicaSnapshotRsp::~E1OASMsgReplicaSnapshotRsp()
{
}
