//
// E1FASServer.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_FAS_SERVER_H
#define _E1SERVICEARBITRATION_FAS_SERVER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1ServiceArbitration/E1RegisteredWorkerServer.h>

namespace Ella {
    class E1BaseServerSessionMessageListener;
    class E1FASMsgEpochReq;
    class E1FASMsgReplicaStateReq;
    class E1NotifiableObject;
    class E1OASMsgSiteInfoRsp;
    class E1OASMsgStandbyExcludeRsp;
    //  W3: OAS -> FAS. siteWorkerID: SiteWorkerID of the Worker on the other end of the session.
    class E1FASServer : public E1RegisteredWorkerServer {
    public:
        E1FASServer(int32 maxAliveCount, int32 aliveInterval, E1BaseServerSessionMessageListener* listener);
        virtual ~E1FASServer();
    protected:
        E1BaseServerSessionMessageListener* _listener;
    protected:
        virtual B1BaseServerSession* createSession(B1ServerSocket* serverSocket) override;
    public:
        SEND_RESULT sendSiteInfoItem(int32 siteWorkerID, const E1NotifiableObject& item);   //  the object message of the item(ex. E1RegistrationListMsg).
        SEND_RESULT sendSiteInfoRsp(int32 siteWorkerID, uint32 requestNumber, const E1OASMsgSiteInfoRsp& rsp);
        SEND_RESULT sendStandbyExcludeRsp(int32 siteWorkerID, uint32 requestNumber, const E1OASMsgStandbyExcludeRsp& rsp);
        uint32 sendEpochReq(int32 siteWorkerID, const E1FASMsgEpochReq& req, uint32 timeout);  //  return request number, 0 if not sent.
        uint32 sendReplicaStateReq(int32 siteWorkerID, const E1FASMsgReplicaStateReq& req, uint32 timeout);    //  return request number, 0 if not sent.
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_FAS_SERVER_H
