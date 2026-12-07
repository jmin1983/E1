//
// E1OperatorState.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_OPERATOR_STATE_H
#define _E1SERVICEARBITRATION_OPERATOR_STATE_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1DataType.h>

#include <E1Base/E1RedisHashmapObject.h>
#include <E1Message/E1NotifiableObject.h>

#include <vector>

namespace Ella {
    class E1OperatorState : public E1NotifiableObject
                          , public E1RedisHashmapObject {
    public:
        E1OperatorState();
        virtual ~E1OperatorState();
    protected:
        DataInt32 _version;     //  also the stop number of a site stop.
        DataBool _siteStop;
        std::pair<const B1String, std::vector<int32> > _noEntryResourceIDs;
    protected:
        void archiveTo(B1Archive* archive) const final;
        void unarchiveFrom(const B1Archive& archive) final;
        B1String redisKey() const final;
        std::shared_ptr<E1MessageObject> createMessageObject() const final;
    public:
        int32 version() const { return _version.second; }
        bool isSiteStop() const { return _siteStop.second; }
        const std::vector<int32>& noEntryResourceIDs() const { return _noEntryResourceIDs.second; }

        void setVersion(int32 value) { _version.second = value; }
        void setSiteStop(bool value) { _siteStop.second = value; }
        void setNoEntryResourceIDs(std::vector<int32>&& value) { _noEntryResourceIDs.second = std::move(value); }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_OPERATOR_STATE_H
