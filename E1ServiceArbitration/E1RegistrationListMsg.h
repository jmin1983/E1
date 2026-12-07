//
// E1RegistrationListMsg.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_REGISTRATION_LIST_MSG_H
#define _E1SERVICEARBITRATION_REGISTRATION_LIST_MSG_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1MessageObject.h>

namespace Ella {
    class E1RegistrationList;
    class E1RegistrationListMsg : public E1MessageObject {
    public:
        E1RegistrationListMsg();
        E1RegistrationListMsg(const E1RegistrationList* objectToArchive);
        virtual ~E1RegistrationListMsg();
    protected:
        std::shared_ptr<B1Object> createObject() const final;
    public:
        const E1RegistrationList* toObject() const;
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1RegistrationListMsg");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_REGISTRATION_LIST_MSG_H
