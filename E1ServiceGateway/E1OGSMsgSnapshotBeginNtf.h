//
// E1OGSMsgSnapshotBeginNtf.h
//
// Library: E1ServiceGateway
// Package: E1ServiceGateway
// Module:  E1ServiceGateway
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEGATEWAY_OGS_MSG_SNAPSHOT_BEGIN_NTF_H
#define _E1SERVICEGATEWAY_OGS_MSG_SNAPSHOT_BEGIN_NTF_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1BaseMessage.h>

namespace Ella {
    class E1OGSMsgSnapshotBeginNtf : public E1BaseMessageNtf {
    public:
        E1OGSMsgSnapshotBeginNtf();
        virtual ~E1OGSMsgSnapshotBeginNtf();
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1OGSMsgSnapshotBeginNtf");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1SERVICEGATEWAY_OGS_MSG_SNAPSHOT_BEGIN_NTF_H
