//
// E1OASStandbyClient.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_OAS_STANDBY_CLIENT_H
#define _E1SERVICEARBITRATION_OAS_STANDBY_CLIENT_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Network/E1BaseClient.h>

namespace Ella {
    class E1BaseClientSessionMessageListener;
    class E1OASMsgOperatorStateReplicaReq;
    class E1OASMsgPermitReplicaReq;
    class E1OASMsgPermitReturnReplicaNtf;
    class E1OASMsgReplicaSnapshotReq;
    //  W2: active leader OAS -> standby leader OAS(all standbys of LeaderConfig).
    class E1OASStandbyClient : public E1BaseClient {
    public:
        E1OASStandbyClient(int32 maxAliveCount, int32 aliveInterval, E1BaseClientSessionMessageListener* listener);
        virtual ~E1OASStandbyClient();
    protected:
        E1BaseClientSessionMessageListener* _listener;
    protected:
        virtual B1BaseClientSession* createE1BaseClientSession(B1ClientSocket* clientSocket, void* param) override;
    public:
        uint32 sendReplicaSnapshotReq(int32 handleID, const E1OASMsgReplicaSnapshotReq& req, uint32 timeout);            //  return request number, 0 if not sent.
        uint32 sendPermitReplicaReq(int32 handleID, const E1OASMsgPermitReplicaReq& req, uint32 timeout);                //  return request number, 0 if not sent.
        uint32 sendOperatorStateReplicaReq(int32 handleID, const E1OASMsgOperatorStateReplicaReq& req, uint32 timeout);  //  return request number, 0 if not sent.
        SEND_RESULT sendPermitReturnReplicaNtf(int32 handleID, const E1OASMsgPermitReturnReplicaNtf& ntf);
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_OAS_STANDBY_CLIENT_H
