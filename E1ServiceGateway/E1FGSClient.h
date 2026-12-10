//
// E1FGSClient.h
//
// Library: E1ServiceGateway
// Package: E1ServiceGateway
// Module:  E1ServiceGateway
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEGATEWAY_FGS_CLIENT_H
#define _E1SERVICEGATEWAY_FGS_CLIENT_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Network/E1BaseClient.h>

namespace Ella {
    class E1BaseClientSessionMessageListener;
    class E1BaseMessage;
    class E1BaseMessageRsp;
    //  W4: OGS -> FGS. carries E1 and product messages.
    class E1FGSClient : public E1BaseClient {
    public:
        E1FGSClient(int32 maxAliveCount, int32 aliveInterval, E1BaseClientSessionMessageListener* listener);
        virtual ~E1FGSClient();
    protected:
        E1BaseClientSessionMessageListener* _listener;
    protected:
        virtual B1BaseClientSession* createE1BaseClientSession(B1ClientSocket* clientSocket, void* param) override;
    public:
        SEND_RESULT sendMessage(int32 handleID, const E1BaseMessage& message, bool isEssential);
        SEND_RESULT sendMessageRsp(int32 handleID, uint32 requestNumber, const E1BaseMessageRsp& message);
    };
}   //  !Ella

#endif  // !_E1SERVICEGATEWAY_FGS_CLIENT_H
