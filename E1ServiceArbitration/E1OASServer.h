//
// E1OASServer.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_OAS_SERVER_H
#define _E1SERVICEARBITRATION_OAS_SERVER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1ServiceArbitration/E1RegisteredWorkerServer.h>

namespace Ella {
    class E1ACSMsgHeldPermitsRsp;
    class E1ACSMsgPermitReturnRsp;
    class E1ACSMsgPermitRsp;
    class E1BaseServerSessionMessageListener;
    class E1OASMsgLeaderActiveNtf;
    class E1OASMsgRollCallReq;
    //  W1: ACS -> leader OAS. siteWorkerID: SiteWorkerID of the Worker on the other end of the session.
    class E1OASServer : public E1RegisteredWorkerServer {
    public:
        E1OASServer(int32 maxAliveCount, int32 aliveInterval, E1BaseServerSessionMessageListener* listener);
        virtual ~E1OASServer();
    protected:
        E1BaseServerSessionMessageListener* _listener;
    protected:
        virtual B1BaseServerSession* createSession(B1ServerSocket* serverSocket) override;
    public:
        SEND_RESULT sendPermitRsp(int32 siteWorkerID, uint32 requestNumber, const E1ACSMsgPermitRsp& rsp);
        SEND_RESULT sendPermitReturnRsp(int32 siteWorkerID, uint32 requestNumber, const E1ACSMsgPermitReturnRsp& rsp);
        SEND_RESULT sendHeldPermitsRsp(int32 siteWorkerID, uint32 requestNumber, const E1ACSMsgHeldPermitsRsp& rsp);
        uint32 sendRollCallReq(int32 siteWorkerID, const E1OASMsgRollCallReq& req, uint32 timeout);  //  return request number, 0 if not sent.
        void sendLeaderActiveNtfToAllSessions(const E1OASMsgLeaderActiveNtf& ntf);              //  Hello accepted sessions only.
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_OAS_SERVER_H
