//
// E1MsgAlarmNtf.h
//
// Library: E1Message
// Package: E1Message
// Module:  E1Message
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1MESSAGE_MSG_ALARM_NTF_H
#define _E1MESSAGE_MSG_ALARM_NTF_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1BaseMessage.h>

namespace Ella {
    class E1MsgAlarmNtf : public E1BaseMessageNtf {
    public:
        E1MsgAlarmNtf();
        virtual ~E1MsgAlarmNtf();
    protected:
        DataInt32 _siteWorkerID;
        DataInt64 _serialNumber;
        DataInt32 _serviceID;
        DataInt32 _code;
        DataInt32 _reason;
        DataBool _cleared;
        DataInt64 _time;
        DataInt32 _microsecond;
    protected:
        void archiveMessage(B1Archive* messageData) const final;
        void unarchiveMessage(const B1Archive& messageData) final;
    public:
        B1String toString() const final;
    public:
        int32 siteWorkerID() const { return _siteWorkerID.second; }
        int64 serialNumber() const { return _serialNumber.second; }
        int32 serviceID() const { return _serviceID.second; }
        int32 code() const { return _code.second; }
        int32 reason() const { return _reason.second; }
        bool isCleared() const { return _cleared.second; }
        int64 time() const { return _time.second; }
        int32 microsecond() const { return _microsecond.second; }

        void setSiteWorkerID(int32 value) { _siteWorkerID.second = value; }
        void setSerialNumber(int64 value) { _serialNumber.second = value; }
        void setServiceID(int32 value) { _serviceID.second = value; }
        void setCode(int32 value) { _code.second = value; }
        void setReason(int32 value) { _reason.second = value; }
        void setCleared(bool value) { _cleared.second = value; }
        void setTime(int64 value) { _time.second = value; }
        void setMicrosecond(int32 value) { _microsecond.second = value; }
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1MsgAlarmNtf");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1MESSAGE_MSG_ALARM_NTF_H
