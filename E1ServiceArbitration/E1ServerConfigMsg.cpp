//
// E1ServerConfigMsg.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1ServerConfig.h"
#include "E1ServerConfigMsg.h"

using namespace Ella;

E1ServerConfigMsg::E1ServerConfigMsg()
    : E1MessageObject(messageString().copy())
{
}

E1ServerConfigMsg::E1ServerConfigMsg(const E1ServerConfig* objectToArchive)
    : E1MessageObject(messageString().copy(), objectToArchive)
{
}

E1ServerConfigMsg::~E1ServerConfigMsg()
{
}

auto E1ServerConfigMsg::createObject() const -> std::shared_ptr<B1Object>
{
    return std::make_shared<E1ServerConfig>();
}

auto E1ServerConfigMsg::toObject() const -> const E1ServerConfig*
{
    return E1MessageObject::toObject<const E1ServerConfig*>();
}
