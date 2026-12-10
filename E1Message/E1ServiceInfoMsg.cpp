//
// E1ServiceInfoMsg.cpp
//
// Library: E1Message
// Package: E1Message
// Module:  E1Message
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Message.h"
#include "E1ServiceInfoMsg.h"
#include "E1ServiceInfo.h"

using namespace Ella;

E1ServiceInfoMsg::E1ServiceInfoMsg()
    : E1MessageObject(messageString().copy())
{
}

E1ServiceInfoMsg::E1ServiceInfoMsg(const E1ServiceInfo* objectToArchive)
    : E1MessageObject(messageString().copy(), objectToArchive)
{
}

E1ServiceInfoMsg::~E1ServiceInfoMsg()
{
}

auto E1ServiceInfoMsg::createObject() const -> std::shared_ptr<B1Object>
{
    return std::make_shared<E1ServiceInfo>();
}

auto E1ServiceInfoMsg::toObject() const -> const E1ServiceInfo*
{
    return E1MessageObject::toObject<const E1ServiceInfo*>();
}
