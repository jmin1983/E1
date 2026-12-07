//
// E1LeaderConfigMsg.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_LEADER_CONFIG_MSG_H
#define _E1SERVICEARBITRATION_LEADER_CONFIG_MSG_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1MessageObject.h>

namespace Ella {
    class E1LeaderConfig;
    class E1LeaderConfigMsg : public E1MessageObject {
    public:
        E1LeaderConfigMsg();
        E1LeaderConfigMsg(const E1LeaderConfig* objectToArchive);
        virtual ~E1LeaderConfigMsg();
    protected:
        std::shared_ptr<B1Object> createObject() const final;
    public:
        const E1LeaderConfig* toObject() const;
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1LeaderConfigMsg");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_LEADER_CONFIG_MSG_H
