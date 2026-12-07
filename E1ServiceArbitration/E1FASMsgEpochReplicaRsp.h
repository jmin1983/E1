//
// E1FASMsgEpochReplicaRsp.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_FAS_MSG_EPOCH_REPLICA_RSP_H
#define _E1SERVICEARBITRATION_FAS_MSG_EPOCH_REPLICA_RSP_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1BaseMessage.h>

namespace Ella {
    class E1FASMsgEpochReplicaRsp : public E1BaseMessageRsp {
    public:
        E1FASMsgEpochReplicaRsp();
        virtual ~E1FASMsgEpochReplicaRsp();
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1FASMsgEpochReplicaRsp");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_FAS_MSG_EPOCH_REPLICA_RSP_H
