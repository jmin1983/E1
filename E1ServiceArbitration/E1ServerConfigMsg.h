//
// E1ServerConfigMsg.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_SERVER_CONFIG_MSG_H
#define _E1SERVICEARBITRATION_SERVER_CONFIG_MSG_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1MessageObject.h>

namespace Ella {
    class E1ServerConfig;
    class E1ServerConfigMsg : public E1MessageObject {
    public:
        E1ServerConfigMsg();
        E1ServerConfigMsg(const E1ServerConfig* objectToArchive);
        virtual ~E1ServerConfigMsg();
    protected:
        std::shared_ptr<B1Object> createObject() const final;
    public:
        const E1ServerConfig* toObject() const;
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1ServerConfigMsg");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_SERVER_CONFIG_MSG_H
