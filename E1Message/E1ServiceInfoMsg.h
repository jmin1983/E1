//
// E1ServiceInfoMsg.h
//
// Library: E1Message
// Package: E1Message
// Module:  E1Message
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1MESSAGE_SERVICE_INFO_MSG_H
#define _E1MESSAGE_SERVICE_INFO_MSG_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1MessageObject.h>

namespace Ella {
    class E1ServiceInfo;
    class E1ServiceInfoMsg : public E1MessageObject {
    public:
        E1ServiceInfoMsg();
        E1ServiceInfoMsg(const E1ServiceInfo* objectToArchive);
        virtual ~E1ServiceInfoMsg();
    protected:
        std::shared_ptr<B1Object> createObject() const final;
    public:
        const E1ServiceInfo* toObject() const;
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1ServiceInfoMsg");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1MESSAGE_SERVICE_INFO_MSG_H
