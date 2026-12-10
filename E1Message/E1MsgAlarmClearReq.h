//
// E1MsgAlarmClearReq.h
//
// Library: E1Message
// Package: E1Message
// Module:  E1Message
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1MESSAGE_MSG_ALARM_CLEAR_REQ_H
#define _E1MESSAGE_MSG_ALARM_CLEAR_REQ_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1BaseMessage.h>

namespace Ella {
    class E1MsgAlarmClearReq : public E1BaseMessageReq {
    public:
        E1MsgAlarmClearReq();
        virtual ~E1MsgAlarmClearReq();
    protected:
        DataInt32 _siteWorkerID;
        DataInt64 _serialNumber;
        DataInt32 _serviceID;
        DataString _resolvedBy;
    protected:
        void archiveMessage(B1Archive* messageData) const final;
        void unarchiveMessage(const B1Archive& messageData) final;
    public:
        B1String toString() const final;
    public:
        int32 siteWorkerID() const { return _siteWorkerID.second; }
        int64 serialNumber() const { return _serialNumber.second; }
        int32 serviceID() const { return _serviceID.second; }
        const B1String& resolvedBy() const { return _resolvedBy.second; }

        void setSiteWorkerID(int32 value) { _siteWorkerID.second = value; }
        void setSerialNumber(int64 value) { _serialNumber.second = value; }
        void setServiceID(int32 value) { _serviceID.second = value; }
        void setResolvedBy(B1String&& value) { _resolvedBy.second = std::move(value); }
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1MsgAlarmClearReq");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1MESSAGE_MSG_ALARM_CLEAR_REQ_H
