//
// E1RegistrationListMsg.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1RegistrationListMsg.h"
#include "E1RegistrationList.h"

using namespace Ella;

E1RegistrationListMsg::E1RegistrationListMsg()
    : E1MessageObject(messageString().copy())
{
}

E1RegistrationListMsg::E1RegistrationListMsg(const E1RegistrationList* objectToArchive)
    : E1MessageObject(messageString().copy(), objectToArchive)
{
}

E1RegistrationListMsg::~E1RegistrationListMsg()
{
}

auto E1RegistrationListMsg::createObject() const -> std::shared_ptr<B1Object>
{
    return std::make_shared<E1RegistrationList>();
}

auto E1RegistrationListMsg::toObject() const -> const E1RegistrationList*
{
    return E1MessageObject::toObject<const E1RegistrationList*>();
}
