//
// E1ServiceGatewayMessageAnalyzerListener.h
//
// Library: E1ServiceGateway
// Package: E1ServiceGateway
// Module:  E1ServiceGateway
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEGATEWAY_SERVICE_GATEWAY_MESSAGE_ANALYZER_LISTENER_H
#define _E1SERVICEGATEWAY_SERVICE_GATEWAY_MESSAGE_ANALYZER_LISTENER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

namespace Ella {
    class E1ServiceGatewayMessageAnalyzerListener {
    public:
        //  return true if message processing is complete.
        //  siteWorkerID: SiteWorkerID of the Worker on the other end of the E-base connection. requestNumber: 0 if not a Req.
#define DEFINE_MESSAGE_LISTENER_FUNC(c) virtual bool onMessage##c(const class c& data, int32 siteWorkerID, uint32 requestNumber)
#define DEFINE_MESSAGE_ANALYZER_LISTENER_FUNC(post_fix) \
    DEFINE_MESSAGE_LISTENER_FUNC(E1MsgAlarmNtf) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1MsgAlarmClearReq) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1MsgAlarmClearRsp) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1MsgEventNtf) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1ServiceInfoMsg) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1OGSMsgSnapshotBeginNtf) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1OGSMsgSnapshotEndNtf) post_fix\

    DEFINE_MESSAGE_ANALYZER_LISTENER_FUNC({ return true; });
#undef DEFINE_MESSAGE_ANALYZER_LISTENER_FUNC
    };
}   //  !Ella

#endif  // !_E1SERVICEGATEWAY_SERVICE_GATEWAY_MESSAGE_ANALYZER_LISTENER_H
