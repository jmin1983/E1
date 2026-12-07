//
// E1BaseServerSessionMessageListener.h
//
// Library: E1Network
// Package: E1Network
// Module:  E1Network
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1NETWORK_BASE_SERVER_SESSION_MESSAGE_LISTENER_H
#define _E1NETWORK_BASE_SERVER_SESSION_MESSAGE_LISTENER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

namespace Ella {
    //  called only for the sessions whose Hello is accepted. siteWorkerID: SiteWorkerID of the Worker on the other end of the session.
    class E1BaseServerSessionMessageListener {
    public:
        virtual void onRecvServerDataTextMessage(int32 siteWorkerID, B1String&& message) {}
        virtual void onRecvServerDataTextMessageBunch(int32 siteWorkerID, int32 index, int32 indexCount, B1String&& message) {}
        virtual void onRecvServerDataBinary(int32 siteWorkerID, int32 index, int32 indexCount, std::vector<uint8>&& binaryData) {}
        virtual void onRecvServerDataTextMessageReq(int32 siteWorkerID, uint32 requestNumber, B1String&& message) {}
        virtual void onServerSessionRequestResult(int32 siteWorkerID, uint32 requestNumber, int32 result, B1String&& response) {}  //  E1BaseProtocol::REQUEST_RESULT.
    };
}   //  !Ella

#endif  // !_E1NETWORK_BASE_SERVER_SESSION_MESSAGE_LISTENER_H
