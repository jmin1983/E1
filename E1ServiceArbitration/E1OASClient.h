//
// E1OASClient.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_OAS_CLIENT_H
#define _E1SERVICEARBITRATION_OAS_CLIENT_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Network/E1BaseClient.h>

namespace Ella {
    class E1ACSMsgHeldPermitsReq;
    class E1ACSMsgPermitReq;
    class E1ACSMsgPermitReturnReq;
    class E1BaseClientSessionMessageListener;
    class E1OASMsgRollCallRsp;
    //  W1: ACS -> leader OAS(active and standby, all at once).
    class E1OASClient : public E1BaseClient {
    public:
        E1OASClient(int32 maxAliveCount, int32 aliveInterval, E1BaseClientSessionMessageListener* listener);
        virtual ~E1OASClient();
    protected:
        E1BaseClientSessionMessageListener* _listener;
    protected:
        virtual B1BaseClientSession* createE1BaseClientSession(B1ClientSocket* clientSocket, void* param) override;
    public:
        uint32 sendPermitReq(int32 handleID, const E1ACSMsgPermitReq& req, uint32 timeout);              //  return request number, 0 if not sent.
        uint32 sendPermitReturnReq(int32 handleID, const E1ACSMsgPermitReturnReq& req, uint32 timeout);  //  return request number, 0 if not sent.
        uint32 sendHeldPermitsReq(int32 handleID, const E1ACSMsgHeldPermitsReq& req, uint32 timeout);    //  return request number, 0 if not sent.
        SEND_RESULT sendRollCallRsp(int32 handleID, uint32 requestNumber, const E1OASMsgRollCallRsp& rsp);
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_OAS_CLIENT_H
