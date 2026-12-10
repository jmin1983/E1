//
// E1OGSMsgSnapshotBeginNtf.cpp
//
// Library: E1ServiceGateway
// Package: E1ServiceGateway
// Module:  E1ServiceGateway
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceGateway.h"
#include "E1OGSMsgSnapshotBeginNtf.h"

using namespace Ella;

E1OGSMsgSnapshotBeginNtf::E1OGSMsgSnapshotBeginNtf()
    : E1BaseMessageNtf(messageString().copy())
{
}

E1OGSMsgSnapshotBeginNtf::~E1OGSMsgSnapshotBeginNtf()
{
}
