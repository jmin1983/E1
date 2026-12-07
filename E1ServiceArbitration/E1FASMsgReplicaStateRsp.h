//
// E1FASMsgReplicaStateRsp.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_FAS_MSG_REPLICA_STATE_RSP_H
#define _E1SERVICEARBITRATION_FAS_MSG_REPLICA_STATE_RSP_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1BaseMessage.h>

namespace Ella {
    class E1FASMsgReplicaStateRsp : public E1BaseMessageRsp {
    public:
        E1FASMsgReplicaStateRsp();
        virtual ~E1FASMsgReplicaStateRsp();
    protected:
        DataInt32 _epoch;
        DataBool _upToDate;    //  a snapshot was received after the process started and the replication numbers have followed on since.
        DataInt32 _replicationNumber;
    protected:
        void archiveMessage(B1Archive* messageData) const final;
        void unarchiveMessage(const B1Archive& messageData) final;
    public:
        B1String toString() const final;
    public:
        int32 epoch() const { return _epoch.second; }
        bool isUpToDate() const { return _upToDate.second; }
        int32 replicationNumber() const { return _replicationNumber.second; }

        void setEpoch(int32 value) { _epoch.second = value; }
        void setUpToDate(bool value) { _upToDate.second = value; }
        void setReplicationNumber(int32 value) { _replicationNumber.second = value; }
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1FASMsgReplicaStateRsp");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_FAS_MSG_REPLICA_STATE_RSP_H
