//
// E1OGSMsgSnapshotEndNtf.cpp
//
// Library: E1ServiceGateway
// Package: E1ServiceGateway
// Module:  E1ServiceGateway
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceGateway.h"
#include "E1OGSMsgSnapshotEndNtf.h"

using namespace Ella;

E1OGSMsgSnapshotEndNtf::E1OGSMsgSnapshotEndNtf()
    : E1BaseMessageNtf(messageString().copy())
{
}

E1OGSMsgSnapshotEndNtf::~E1OGSMsgSnapshotEndNtf()
{
}
