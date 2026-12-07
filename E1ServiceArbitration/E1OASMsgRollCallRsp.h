//
// E1OASMsgRollCallRsp.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_OAS_MSG_ROLL_CALL_RSP_H
#define _E1SERVICEARBITRATION_OAS_MSG_ROLL_CALL_RSP_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1BaseMessage.h>

#include <vector>

namespace Ella {
    class E1OASMsgRollCallRsp : public E1BaseMessageRsp {
    public:
        E1OASMsgRollCallRsp();
        virtual ~E1OASMsgRollCallRsp();
    public:
        enum ROLL_CALL_RESULT {
            RESULT_CHECKING = RESULT_RESERVED_BEGIN,
        };
    protected:
        std::pair<const B1String, std::vector<int32> > _resourceIDs;
    protected:
        void archiveMessage(B1Archive* messageData) const final;
        void unarchiveMessage(const B1Archive& messageData) final;
    public:
        B1String toString() const final;
    public:
        const std::vector<int32>& resourceIDs() const { return _resourceIDs.second; }

        void setResourceIDs(std::vector<int32>&& value) { _resourceIDs.second = std::move(value); }
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1OASMsgRollCallRsp");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_OAS_MSG_ROLL_CALL_RSP_H
