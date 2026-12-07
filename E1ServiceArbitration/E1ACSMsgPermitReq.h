//
// E1ACSMsgPermitReq.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_ACS_MSG_PERMIT_REQ_H
#define _E1SERVICEARBITRATION_ACS_MSG_PERMIT_REQ_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1BaseMessage.h>

#include <vector>

namespace Ella {
    class E1ACSMsgPermitReq : public E1BaseMessageReq {
    public:
        E1ACSMsgPermitReq();
        virtual ~E1ACSMsgPermitReq();
    protected:
        DataInt32 _epoch;
        std::pair<const B1String, std::vector<int32> > _resourceIDs;
    protected:
        void archiveMessage(B1Archive* messageData) const final;
        void unarchiveMessage(const B1Archive& messageData) final;
    public:
        B1String toString() const final;
    public:
        int32 epoch() const { return _epoch.second; }
        const std::vector<int32>& resourceIDs() const { return _resourceIDs.second; }

        void setEpoch(int32 value) { _epoch.second = value; }
        void setResourceIDs(std::vector<int32>&& value) { _resourceIDs.second = std::move(value); }
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1ACSMsgPermitReq");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_ACS_MSG_PERMIT_REQ_H
