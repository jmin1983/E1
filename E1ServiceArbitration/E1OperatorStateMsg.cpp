//
// E1OperatorStateMsg.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1OperatorStateMsg.h"
#include "E1OperatorState.h"

using namespace Ella;

E1OperatorStateMsg::E1OperatorStateMsg()
    : E1MessageObject(messageString().copy())
{
}

E1OperatorStateMsg::E1OperatorStateMsg(const E1OperatorState* objectToArchive)
    : E1MessageObject(messageString().copy(), objectToArchive)
{
}

E1OperatorStateMsg::~E1OperatorStateMsg()
{
}

auto E1OperatorStateMsg::createObject() const -> std::shared_ptr<B1Object>
{
    return std::make_shared<E1OperatorState>();
}

auto E1OperatorStateMsg::toObject() const -> const E1OperatorState*
{
    return E1MessageObject::toObject<const E1OperatorState*>();
}
