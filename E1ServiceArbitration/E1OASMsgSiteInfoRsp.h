//
// E1OASMsgSiteInfoRsp.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_OAS_MSG_SITE_INFO_RSP_H
#define _E1SERVICEARBITRATION_OAS_MSG_SITE_INFO_RSP_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1BaseMessage.h>

namespace Ella {
    class E1OASMsgSiteInfoRsp : public E1BaseMessageRsp {
    public:
        E1OASMsgSiteInfoRsp();
        virtual ~E1OASMsgSiteInfoRsp();
    protected:
        DataString _name;
        DataInt32 _version;
    protected:
        void archiveMessage(B1Archive* messageData) const final;
        void unarchiveMessage(const B1Archive& messageData) final;
    public:
        B1String toString() const final;
    public:
        const B1String& name() const { return _name.second; }
        int32 version() const { return _version.second; }

        void setName(B1String&& value) { _name.second = std::move(value); }
        void setVersion(int32 value) { _version.second = value; }
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1OASMsgSiteInfoRsp");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_OAS_MSG_SITE_INFO_RSP_H
