//
// E1MessageObject.cpp
//
// Library: E1Message
// Package: E1Message
// Module:  E1Message
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Message.h"
#include "E1MessageObject.h"

#include <B1Base/B1Archive.h>

using namespace Ella;

E1MessageObject::E1MessageObject(B1String&& messageID)
    : E1BaseMessage(std::move(messageID))
    , _objectToArchive(nullptr)
    , _unarchivedObject()
{
}

E1MessageObject::E1MessageObject(B1String&& messageID, const B1Object* objectToArchive)
    : E1BaseMessage(std::move(messageID))
    , _objectToArchive(objectToArchive)
    , _unarchivedObject()
{
}

E1MessageObject::~E1MessageObject()
{
}

void E1MessageObject::archiveMessage(B1Archive* messageData) const
{
    if (_objectToArchive) {
        messageData->fromObject(*_objectToArchive);
    }
}

void E1MessageObject::unarchiveMessage(const B1Archive& messageData)
{
    auto object = createObject();
    if (object) {
        messageData.toObject(object.get());
    }
    _unarchivedObject = object;
}
