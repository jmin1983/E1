//
// E1LeaderConfigMsg.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1LeaderConfigMsg.h"
#include "E1LeaderConfig.h"

using namespace Ella;

E1LeaderConfigMsg::E1LeaderConfigMsg()
    : E1MessageObject(messageString().copy())
{
}

E1LeaderConfigMsg::E1LeaderConfigMsg(const E1LeaderConfig* objectToArchive)
    : E1MessageObject(messageString().copy(), objectToArchive)
{
}

E1LeaderConfigMsg::~E1LeaderConfigMsg()
{
}

auto E1LeaderConfigMsg::createObject() const -> std::shared_ptr<B1Object>
{
    return std::make_shared<E1LeaderConfig>();
}

auto E1LeaderConfigMsg::toObject() const -> const E1LeaderConfig*
{
    return E1MessageObject::toObject<const E1LeaderConfig*>();
}
