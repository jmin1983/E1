//
// E1LeaderConfig.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_LEADER_CONFIG_H
#define _E1SERVICEARBITRATION_LEADER_CONFIG_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1DataType.h>

#include <E1Base/E1RedisHashmapObject.h>
#include <E1Message/E1NotifiableObject.h>
#include <E1ServiceArbitration/E1RegisteredWorker.h>

#include <vector>

namespace Ella {
    class E1LeaderConfig : public E1NotifiableObject
                         , public E1RedisHashmapObject {
    public:
        E1LeaderConfig();
        virtual ~E1LeaderConfig();
    protected:
        DataInt32 _version;
        DataInt32 _epoch;
        DataInt32 _activeSiteWorkerID;
        std::pair<const B1String, std::vector<E1RegisteredWorker> > _leaders;  //  active and standby leaders.
    protected:
        void archiveTo(B1Archive* archive) const final;
        void unarchiveFrom(const B1Archive& archive) final;
        B1String redisKey() const final;
        std::shared_ptr<E1MessageObject> createMessageObject() const final;
    public:
        int32 version() const { return _version.second; }
        int32 epoch() const { return _epoch.second; }
        int32 activeSiteWorkerID() const { return _activeSiteWorkerID.second; }
        const std::vector<E1RegisteredWorker>& leaders() const { return _leaders.second; }

        void setVersion(int32 value) { _version.second = value; }
        void setEpoch(int32 value) { _epoch.second = value; }
        void setActiveSiteWorkerID(int32 value) { _activeSiteWorkerID.second = value; }
        void addLeader(E1RegisteredWorker&& leader) { _leaders.second.push_back(std::move(leader)); }
        void clearLeaders() { _leaders.second.clear(); }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_LEADER_CONFIG_H
