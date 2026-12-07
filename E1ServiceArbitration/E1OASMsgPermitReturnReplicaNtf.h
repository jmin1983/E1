//
// E1OASMsgPermitReturnReplicaNtf.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_OAS_MSG_PERMIT_RETURN_REPLICA_NTF_H
#define _E1SERVICEARBITRATION_OAS_MSG_PERMIT_RETURN_REPLICA_NTF_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1BaseMessage.h>
#include <E1ServiceArbitration/E1Permit.h>

#include <vector>

namespace Ella {
    class E1OASMsgPermitReturnReplicaNtf : public E1BaseMessageNtf {
    public:
        E1OASMsgPermitReturnReplicaNtf();
        virtual ~E1OASMsgPermitReturnReplicaNtf();
    protected:
        DataInt32 _epoch;
        DataInt32 _replicationNumber;
        DataString _workerID;
        std::pair<const B1String, std::vector<E1Permit> > _permits;
    protected:
        void archiveMessage(B1Archive* messageData) const final;
        void unarchiveMessage(const B1Archive& messageData) final;
    public:
        B1String toString() const final;
    public:
        int32 epoch() const { return _epoch.second; }
        int32 replicationNumber() const { return _replicationNumber.second; }
        const B1String& workerID() const { return _workerID.second; }
        const std::vector<E1Permit>& permits() const { return _permits.second; }

        void setEpoch(int32 value) { _epoch.second = value; }
        void setReplicationNumber(int32 value) { _replicationNumber.second = value; }
        void setWorkerID(B1String&& value) { _workerID.second = std::move(value); }
        void addPermit(E1Permit&& value) { _permits.second.push_back(std::move(value)); }
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1OASMsgPermitReturnReplicaNtf");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_OAS_MSG_PERMIT_RETURN_REPLICA_NTF_H
