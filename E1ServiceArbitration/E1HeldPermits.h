//
// E1HeldPermits.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_HELD_PERMITS_H
#define _E1SERVICEARBITRATION_HELD_PERMITS_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1DataType.h>

#include <E1Base/E1RedisHashmapObject.h>
#include <E1ServiceArbitration/E1Permit.h>

#include <vector>

namespace Ella {
    //  permits held by one OHT: a row of the leader permit table.
    class E1HeldPermits : public E1RedisHashmapObject {
    public:
        E1HeldPermits();
        E1HeldPermits(E1HeldPermits&& r) noexcept;
        virtual ~E1HeldPermits();
    protected:
        DataString _workerID;
        std::pair<const B1String, std::vector<E1Permit> > _permits;
    protected:
        void archiveTo(B1Archive* archive) const final;
        void unarchiveFrom(const B1Archive& archive) final;
        B1String redisKey() const final;
        bool isValidToMakeRedisString() const final;
    public:
        const B1String& workerID() const { return _workerID.second; }
        const std::vector<E1Permit>& permits() const { return _permits.second; }

        void setWorkerID(B1String&& value) { _workerID.second = std::move(value); }
        void addPermit(E1Permit&& permit) { _permits.second.push_back(std::move(permit)); }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_HELD_PERMITS_H
