//
// E1BaseClientSessionMessageListener.h
//
// Library: E1Network
// Package: E1Network
// Module:  E1Network
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1NETWORK_BASE_CLIENT_SESSION_MESSAGE_LISTENER_H
#define _E1NETWORK_BASE_CLIENT_SESSION_MESSAGE_LISTENER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

namespace Ella {
    //  handleID: the connection(B1 network handle given to connect()). siteWorkerID: SiteWorkerID of the Worker on the other end, from the accepted Hello.
    class E1BaseClientSessionMessageListener {
    public:
        virtual void onClientSessionConnected(int32 handleID) {}
        virtual void onClientSessionDisconnected(int32 handleID) {}
        virtual void onClientSessionHelloResult(int32 handleID, int32 result, const B1String& reason) {}   //  E1BaseProtocol::HELLO_RESULT.
        virtual void onRecvClientDataTextMessage(int32 handleID, int32 siteWorkerID, B1String&& message) {}
        virtual void onRecvClientDataTextMessageBunch(int32 handleID, int32 siteWorkerID, int32 index, int32 indexCount, B1String&& message) {}
        virtual void onRecvClientDataBinary(int32 handleID, int32 siteWorkerID, int32 index, int32 indexCount, std::vector<uint8>&& binaryData) {}
        virtual void onRecvClientDataTextMessageReq(int32 handleID, int32 siteWorkerID, uint32 requestNumber, B1String&& message) {}
        virtual void onClientSessionRequestResult(int32 handleID, uint32 requestNumber, int32 result, B1String&& response) {}  //  E1BaseProtocol::REQUEST_RESULT.
    };
}   //  !Ella

#endif  // !_E1NETWORK_BASE_CLIENT_SESSION_MESSAGE_LISTENER_H
