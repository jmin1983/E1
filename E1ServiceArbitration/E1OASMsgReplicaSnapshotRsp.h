//
// E1OASMsgReplicaSnapshotRsp.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_OAS_MSG_REPLICA_SNAPSHOT_RSP_H
#define _E1SERVICEARBITRATION_OAS_MSG_REPLICA_SNAPSHOT_RSP_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1BaseMessage.h>

namespace Ella {
    class E1OASMsgReplicaSnapshotRsp : public E1BaseMessageRsp {
    public:
        E1OASMsgReplicaSnapshotRsp();
        virtual ~E1OASMsgReplicaSnapshotRsp();
    public:
        enum REPLICA_SNAPSHOT_RESULT {
            RESULT_NOT_ACTIVE_LEADER = RESULT_RESERVED_BEGIN,
        };
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1OASMsgReplicaSnapshotRsp");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_OAS_MSG_REPLICA_SNAPSHOT_RSP_H
