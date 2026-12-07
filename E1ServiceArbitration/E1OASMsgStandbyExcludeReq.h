//
// E1OASMsgStandbyExcludeReq.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_OAS_MSG_STANDBY_EXCLUDE_REQ_H
#define _E1SERVICEARBITRATION_OAS_MSG_STANDBY_EXCLUDE_REQ_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1BaseMessage.h>

namespace Ella {
    class E1OASMsgStandbyExcludeReq : public E1BaseMessageReq {
    public:
        E1OASMsgStandbyExcludeReq();
        virtual ~E1OASMsgStandbyExcludeReq();
    protected:
        DataInt32 _epoch;
        DataInt32 _standbySiteWorkerID;
    protected:
        void archiveMessage(B1Archive* messageData) const final;
        void unarchiveMessage(const B1Archive& messageData) final;
    public:
        B1String toString() const final;
    public:
        int32 epoch() const { return _epoch.second; }
        int32 standbySiteWorkerID() const { return _standbySiteWorkerID.second; }

        void setEpoch(int32 value) { _epoch.second = value; }
        void setStandbySiteWorkerID(int32 value) { _standbySiteWorkerID.second = value; }
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1OASMsgStandbyExcludeReq");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_OAS_MSG_STANDBY_EXCLUDE_REQ_H
