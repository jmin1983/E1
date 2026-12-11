//
// E1MsgRepublishNtf.h
//
// Library: E1Message
// Package: E1Message
// Module:  E1Message
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1MESSAGE_MSG_REPUBLISH_NTF_H
#define _E1MESSAGE_MSG_REPUBLISH_NTF_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1BaseMessage.h>

namespace Ella {
    //  to every service of the Worker on "System": publish the current states again.
    class E1MsgRepublishNtf : public E1BaseMessageNtf {
    public:
        E1MsgRepublishNtf();
        virtual ~E1MsgRepublishNtf();
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1MsgRepublishNtf");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1MESSAGE_MSG_REPUBLISH_NTF_H
