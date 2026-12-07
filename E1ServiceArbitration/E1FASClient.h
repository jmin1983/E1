//
// E1FASClient.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_FAS_CLIENT_H
#define _E1SERVICEARBITRATION_FAS_CLIENT_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Network/E1BaseClient.h>

namespace Ella {
    class E1BaseClientSessionMessageListener;
    class E1FASMsgEpochRsp;
    class E1FASMsgReplicaStateRsp;
    class E1OASMsgSiteInfoReq;
    class E1OASMsgStandbyExcludeReq;
    //  W3: OAS -> FAS.
    class E1FASClient : public E1BaseClient {
    public:
        E1FASClient(int32 maxAliveCount, int32 aliveInterval, E1BaseClientSessionMessageListener* listener);
        virtual ~E1FASClient();
    protected:
        E1BaseClientSessionMessageListener* _listener;
    protected:
        virtual B1BaseClientSession* createE1BaseClientSession(B1ClientSocket* clientSocket, void* param) override;
    public:
        uint32 sendSiteInfoReq(int32 handleID, const E1OASMsgSiteInfoReq& req, uint32 timeout);    //  return request number, 0 if not sent.
        uint32 sendStandbyExcludeReq(int32 handleID, const E1OASMsgStandbyExcludeReq& req, uint32 timeout);  //  return request number, 0 if not sent.
        SEND_RESULT sendEpochRsp(int32 handleID, uint32 requestNumber, const E1FASMsgEpochRsp& rsp);
        SEND_RESULT sendReplicaStateRsp(int32 handleID, uint32 requestNumber, const E1FASMsgReplicaStateRsp& rsp);
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_FAS_CLIENT_H
