//
// E1MessageObject.h
//
// Library: E1Message
// Package: E1Message
// Module:  E1Message
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1MESSAGE_MESSAGE_OBJECT_H
#define _E1MESSAGE_MESSAGE_OBJECT_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1BaseMessage.h>

#include <memory>

namespace Ella {
    //  message that carries one object: the object fields are the MessageData. name: object name + Msg.
    class E1MessageObject : public E1BaseMessage {
    protected:
        E1MessageObject(B1String&& messageID);
        E1MessageObject(B1String&& messageID, const B1Object* objectToArchive);
    public:
        virtual ~E1MessageObject();
    private:
        const B1Object* _objectToArchive;
        std::shared_ptr<B1Object> _unarchivedObject;
    protected:
        virtual std::shared_ptr<B1Object> createObject() const = 0;
    private:
        void archiveMessage(B1Archive* messageData) const final;
        void unarchiveMessage(const B1Archive& messageData) final;
    public:
        template <typename T> T toObject() const { return dynamic_cast<T>(_unarchivedObject.get()); }
    };
}   //  !Ella

#endif  // !_E1MESSAGE_MESSAGE_OBJECT_H
