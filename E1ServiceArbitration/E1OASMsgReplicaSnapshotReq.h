//
// E1OASMsgReplicaSnapshotReq.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_OAS_MSG_REPLICA_SNAPSHOT_REQ_H
#define _E1SERVICEARBITRATION_OAS_MSG_REPLICA_SNAPSHOT_REQ_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1BaseMessage.h>
#include <E1ServiceArbitration/E1HeldPermits.h>
#include <E1ServiceArbitration/E1OperatorState.h>

#include <vector>

namespace Ella {
    class E1OASMsgReplicaSnapshotReq : public E1BaseMessageReq {
    public:
        E1OASMsgReplicaSnapshotReq();
        virtual ~E1OASMsgReplicaSnapshotReq();
    protected:
        DataInt32 _epoch;
        DataInt32 _replicationNumber;
        std::pair<const B1String, E1OperatorState> _operatorState;
        std::pair<const B1String, std::vector<E1HeldPermits> > _heldPermits;
    protected:
        void archiveMessage(B1Archive* messageData) const final;
        void unarchiveMessage(const B1Archive& messageData) final;
    public:
        B1String toString() const final;
    public:
        int32 epoch() const { return _epoch.second; }
        int32 replicationNumber() const { return _replicationNumber.second; }
        const E1OperatorState& operatorState() const { return _operatorState.second; }
        const std::vector<E1HeldPermits>& heldPermits() const { return _heldPermits.second; }

        void setEpoch(int32 value) { _epoch.second = value; }
        void setReplicationNumber(int32 value) { _replicationNumber.second = value; }
        void setOperatorState(const E1OperatorState& value);
        void addHeldPermits(E1HeldPermits&& value) { _heldPermits.second.push_back(std::move(value)); }
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1OASMsgReplicaSnapshotReq");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_OAS_MSG_REPLICA_SNAPSHOT_REQ_H
