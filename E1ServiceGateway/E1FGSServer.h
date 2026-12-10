//
// E1FGSServer.h
//
// Library: E1ServiceGateway
// Package: E1ServiceGateway
// Module:  E1ServiceGateway
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEGATEWAY_FGS_SERVER_H
#define _E1SERVICEGATEWAY_FGS_SERVER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Service/E1RegisteredWorkerServer.h>

namespace Ella {
    class E1BaseMessage;
    class E1BaseMessageReq;
    class E1BaseMessageRsp;
    class E1BaseServerSessionMessageListener;
    //  W4: OGS -> FGS. carries E1 and product messages. siteWorkerID: SiteWorkerID of the Worker on the other end of the session.
    class E1FGSServer : public E1RegisteredWorkerServer {
    public:
        E1FGSServer(int32 maxAliveCount, int32 aliveInterval, E1BaseServerSessionMessageListener* listener);
        virtual ~E1FGSServer();
    protected:
        E1BaseServerSessionMessageListener* _listener;
    protected:
        virtual B1BaseServerSession* createSession(B1ServerSocket* serverSocket) override;
    public:
        SEND_RESULT sendMessage(int32 siteWorkerID, const E1BaseMessage& message);
        uint32 sendMessageReq(int32 siteWorkerID, const E1BaseMessageReq& message, uint32 timeout);    //  return request number, 0 if not sent.
        SEND_RESULT sendMessageRsp(int32 siteWorkerID, uint32 requestNumber, const E1BaseMessageRsp& message);
    };
}   //  !Ella

#endif  // !_E1SERVICEGATEWAY_FGS_SERVER_H
