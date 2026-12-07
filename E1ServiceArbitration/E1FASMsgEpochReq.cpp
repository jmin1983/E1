//
// E1FASMsgEpochReq.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1FASMsgEpochReq.h"

using namespace Ella;

E1FASMsgEpochReq::E1FASMsgEpochReq()
    : E1BaseMessageReq(messageString().copy())
{
}

E1FASMsgEpochReq::~E1FASMsgEpochReq()
{
}
