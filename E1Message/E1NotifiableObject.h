//
// E1NotifiableObject.h
//
// Library: E1Message
// Package: E1Message
// Module:  E1Message
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1MESSAGE_NOTIFIABLE_OBJECT_H
#define _E1MESSAGE_NOTIFIABLE_OBJECT_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1Object.h>

#include <memory>

namespace Ella {
    class E1MessageObject;
    class E1NotifiableObject : public virtual B1Object {
    public:
        E1NotifiableObject();
        virtual ~E1NotifiableObject();
    protected:
        virtual std::shared_ptr<E1MessageObject> createMessageObject() const = 0;
    public:
        B1String toMessage() const;
    };
}   //  !Ella

#endif  // !_E1MESSAGE_NOTIFIABLE_OBJECT_H
