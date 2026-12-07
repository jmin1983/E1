//
// E1LeaderPermitState.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_LEADER_PERMIT_STATE_H
#define _E1SERVICEARBITRATION_LEADER_PERMIT_STATE_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1DataType.h>

#include <E1Base/E1RedisHashmapObject.h>

namespace Ella {
    //  the epoch and the replication number that the leader permit table (LeaderPermit:<WorkerID>) was written under.
    class E1LeaderPermitState : public E1RedisHashmapObject {
    public:
        E1LeaderPermitState();
        virtual ~E1LeaderPermitState();
    protected:
        DataInt32 _epoch;
        DataInt32 _replicationNumber;
    protected:
        void archiveTo(B1Archive* archive) const final;
        void unarchiveFrom(const B1Archive& archive) final;
        B1String redisKey() const final;
    public:
        int32 epoch() const { return _epoch.second; }
        int32 replicationNumber() const { return _replicationNumber.second; }

        void setEpoch(int32 value) { _epoch.second = value; }
        void setReplicationNumber(int32 value) { _replicationNumber.second = value; }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_LEADER_PERMIT_STATE_H
