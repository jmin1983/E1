//
// E1NotifiableObject.cpp
//
// Library: E1Message
// Package: E1Message
// Module:  E1Message
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Message.h"
#include "E1NotifiableObject.h"
#include "E1MessageObject.h"

using namespace Ella;

E1NotifiableObject::E1NotifiableObject()
    : B1Object()
{
}

E1NotifiableObject::~E1NotifiableObject()
{
}

B1String E1NotifiableObject::toMessage() const
{
    B1String message;
    auto messageObject = createMessageObject();
    if (messageObject) {
        messageObject->composeToJson(&message);
    }
    return message;
}
