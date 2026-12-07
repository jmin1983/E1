//
// E1FASMsgReplicaStateReq.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_FAS_MSG_REPLICA_STATE_REQ_H
#define _E1SERVICEARBITRATION_FAS_MSG_REPLICA_STATE_REQ_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1BaseMessage.h>

namespace Ella {
    class E1FASMsgReplicaStateReq : public E1BaseMessageReq {
    public:
        E1FASMsgReplicaStateReq();
        virtual ~E1FASMsgReplicaStateReq();
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1FASMsgReplicaStateReq");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_FAS_MSG_REPLICA_STATE_REQ_H
