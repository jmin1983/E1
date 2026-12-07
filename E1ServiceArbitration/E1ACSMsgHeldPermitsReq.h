//
// E1ACSMsgHeldPermitsReq.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_ACS_MSG_HELD_PERMITS_REQ_H
#define _E1SERVICEARBITRATION_ACS_MSG_HELD_PERMITS_REQ_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1BaseMessage.h>

namespace Ella {
    class E1ACSMsgHeldPermitsReq : public E1BaseMessageReq {
    public:
        E1ACSMsgHeldPermitsReq();
        virtual ~E1ACSMsgHeldPermitsReq();
    protected:
        DataInt32 _epoch;
    protected:
        void archiveMessage(B1Archive* messageData) const final;
        void unarchiveMessage(const B1Archive& messageData) final;
    public:
        B1String toString() const final;
    public:
        int32 epoch() const { return _epoch.second; }

        void setEpoch(int32 value) { _epoch.second = value; }
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1ACSMsgHeldPermitsReq");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_ACS_MSG_HELD_PERMITS_REQ_H
