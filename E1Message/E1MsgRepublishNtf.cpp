//
// E1MsgRepublishNtf.cpp
//
// Library: E1Message
// Package: E1Message
// Module:  E1Message
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Message.h"
#include "E1MsgRepublishNtf.h"

using namespace Ella;

E1MsgRepublishNtf::E1MsgRepublishNtf()
    : E1BaseMessageNtf(messageString().copy())
{
}

E1MsgRepublishNtf::~E1MsgRepublishNtf()
{
}
