//
// E1OASMsgLeaderActiveNtf.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_OAS_MSG_LEADER_ACTIVE_NTF_H
#define _E1SERVICEARBITRATION_OAS_MSG_LEADER_ACTIVE_NTF_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1BaseMessage.h>

namespace Ella {
    class E1OASMsgLeaderActiveNtf : public E1BaseMessageNtf {
    public:
        E1OASMsgLeaderActiveNtf();
        virtual ~E1OASMsgLeaderActiveNtf();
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
            static B1String s_messageString("E1OASMsgLeaderActiveNtf");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_OAS_MSG_LEADER_ACTIVE_NTF_H
