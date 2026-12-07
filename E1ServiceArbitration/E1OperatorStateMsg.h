//
// E1OperatorStateMsg.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_OPERATOR_STATE_MSG_H
#define _E1SERVICEARBITRATION_OPERATOR_STATE_MSG_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1MessageObject.h>

namespace Ella {
    class E1OperatorState;
    class E1OperatorStateMsg : public E1MessageObject {
    public:
        E1OperatorStateMsg();
        E1OperatorStateMsg(const E1OperatorState* objectToArchive);
        virtual ~E1OperatorStateMsg();
    protected:
        std::shared_ptr<B1Object> createObject() const final;
    public:
        const E1OperatorState* toObject() const;
    public:
        static const B1String& messageString()
        {
            static B1String s_messageString("E1OperatorStateMsg");
            return s_messageString;
        }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_OPERATOR_STATE_MSG_H
