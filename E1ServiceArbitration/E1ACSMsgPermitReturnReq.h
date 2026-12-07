//
// E1ACSMsgPermitReturnReq.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_ACS_MSG_PERMIT_RETURN_REQ_H
#define _E1SERVICEARBITRATION_ACS_MSG_PERMIT_RETURN_REQ_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1BaseMessage.h>
#include <E1ServiceArbitration/E1Permit.h>

#include <vector>

namespace Ella {
    class E1ACSMsgPermitReturnReq : public E1BaseMessageReq {
    public:
        E1ACSMsgPermitReturnReq();
        virtual ~E1ACSMsgPermitReturnReq();
    protected:
        DataInt32 _epoch;
        std::pair<const B1String, std::vector<E1Permit> > _permits;
    protected:
        void archiveMessage(B1Archive* messageData) const final;
        void unarchiveMessage(const B1Archive& messageData) final;
    public:
        B1String toString() const final;
    public:
        int32 epoch() const { return _epoch.second; }
        const std::vector<E1Permit>& permits() const { return _permits.second; }

        void setEpoch(int32 value) { _epoch.second = value; }
        void addPermit(E1Permit&& permit) { _permits.second.push_back(std::move(permit)); }
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1ACSMsgPermitReturnReq");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_ACS_MSG_PERMIT_RETURN_REQ_H
