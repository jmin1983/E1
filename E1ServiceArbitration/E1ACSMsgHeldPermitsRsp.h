//
// E1ACSMsgHeldPermitsRsp.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_ACS_MSG_HELD_PERMITS_RSP_H
#define _E1SERVICEARBITRATION_ACS_MSG_HELD_PERMITS_RSP_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1BaseMessage.h>
#include <E1ServiceArbitration/E1Permit.h>

#include <vector>

namespace Ella {
    class E1ACSMsgHeldPermitsRsp : public E1BaseMessageRsp {
    public:
        E1ACSMsgHeldPermitsRsp();
        virtual ~E1ACSMsgHeldPermitsRsp();
    public:
        enum HELD_PERMITS_RESULT {
            RESULT_NOT_ACTIVE_LEADER = RESULT_RESERVED_BEGIN,
        };
    protected:
        std::pair<const B1String, std::vector<E1Permit> > _permits;
    protected:
        void archiveMessage(B1Archive* messageData) const final;
        void unarchiveMessage(const B1Archive& messageData) final;
    public:
        B1String toString() const final;
    public:
        const std::vector<E1Permit>& permits() const { return _permits.second; }

        void addPermit(E1Permit&& permit) { _permits.second.push_back(std::move(permit)); }
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1ACSMsgHeldPermitsRsp");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_ACS_MSG_HELD_PERMITS_RSP_H
