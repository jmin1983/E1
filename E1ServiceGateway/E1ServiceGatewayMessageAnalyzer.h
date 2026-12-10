//
// E1ServiceGatewayMessageAnalyzer.h
//
// Library: E1ServiceGateway
// Package: E1ServiceGateway
// Module:  E1ServiceGateway
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEGATEWAY_SERVICE_GATEWAY_MESSAGE_ANALYZER_H
#define _E1SERVICEGATEWAY_SERVICE_GATEWAY_MESSAGE_ANALYZER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1MessageAnalyzer.h>

namespace Ella {
    class E1ServiceGatewayMessageAnalyzerListener;
    //  When adding a new message: E1ServiceGatewayMessageAnalyzerListener, enum MSG, implInitialize(), implAnalyzeMessage().
    //  a product message is MESSAGE_IGNORED here: the service passes it to the product analyzer.
    class E1ServiceGatewayMessageAnalyzer : public E1MessageAnalyzer {
    public:
        E1ServiceGatewayMessageAnalyzer(E1ServiceGatewayMessageAnalyzerListener* listener);
        virtual ~E1ServiceGatewayMessageAnalyzer();
    protected:
#define MAKE_MSG_ENUM(c) MSG_##c
        enum MSG {
            MSG_UNKNOWN = -1,
            MAKE_MSG_ENUM(E1MsgAlarmNtf),
            MAKE_MSG_ENUM(E1MsgAlarmClearReq),
            MAKE_MSG_ENUM(E1MsgAlarmClearRsp),
            MAKE_MSG_ENUM(E1MsgEventNtf),
            MAKE_MSG_ENUM(E1ServiceInfoMsg),
            MAKE_MSG_ENUM(E1OGSMsgSnapshotBeginNtf),
            MAKE_MSG_ENUM(E1OGSMsgSnapshotEndNtf),
            MSG_COUNTS,
        };
    protected:
        E1ServiceGatewayMessageAnalyzerListener* _listener;
    protected:
        int32 messageCount() const final;
        bool implInitialize() final;
        MESSAGE_RESULT implAnalyzeMessage(int32 message, const B1Archive& archive, int32 siteWorkerID, uint32 requestNumber) const final;
    };
}   //  !Ella

#endif  // !_E1SERVICEGATEWAY_SERVICE_GATEWAY_MESSAGE_ANALYZER_H
