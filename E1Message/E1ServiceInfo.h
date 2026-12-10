//
// E1ServiceInfo.h
//
// Library: E1Message
// Package: E1Message
// Module:  E1Message
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1MESSAGE_SERVICE_INFO_H
#define _E1MESSAGE_SERVICE_INFO_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1DataType.h>

#include <E1Base/E1RedisHashmapObject.h>
#include <E1Message/E1NotifiableObject.h>

namespace Ella {
    class E1ServiceInfo : public E1NotifiableObject
                        , public E1RedisHashmapObject {
    public:
        E1ServiceInfo();
        virtual ~E1ServiceInfo();
    protected:
        DataInt32 _serviceID;
        DataInt32 _buildNum;
        DataInt64 _startTime;
        DataInt32 _startMicrosecond;
    protected:
        void archiveTo(B1Archive* archive) const final;
        void unarchiveFrom(const B1Archive& archive) final;
        B1String redisKey() const final;
        std::shared_ptr<E1MessageObject> createMessageObject() const final;
    public:
        int32 serviceID() const { return _serviceID.second; }
        int32 buildNum() const { return _buildNum.second; }
        int64 startTime() const { return _startTime.second; }
        int32 startMicrosecond() const { return _startMicrosecond.second; }

        void setServiceID(int32 value) { _serviceID.second = value; }
        void setBuildNum(int32 value) { _buildNum.second = value; }
        void setStartTime(int64 value) { _startTime.second = value; }
        void setStartMicrosecond(int32 value) { _startMicrosecond.second = value; }
    };
}   //  !Ella

#endif  // !_E1MESSAGE_SERVICE_INFO_H
