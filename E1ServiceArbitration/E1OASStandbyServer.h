//
// E1OASStandbyServer.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_OAS_STANDBY_SERVER_H
#define _E1SERVICEARBITRATION_OAS_STANDBY_SERVER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1ServiceArbitration/E1RegisteredWorkerServer.h>

namespace Ella {
    class E1BaseServerSessionMessageListener;
    class E1OASMsgOperatorStateReplicaRsp;
    class E1OASMsgPermitReplicaRsp;
    class E1OASMsgReplicaSnapshotRsp;
    //  W2: active leader OAS -> standby leader OAS. siteWorkerID: SiteWorkerID of the Worker on the other end of the session.
    class E1OASStandbyServer : public E1RegisteredWorkerServer {
    public:
        E1OASStandbyServer(int32 maxAliveCount, int32 aliveInterval, E1BaseServerSessionMessageListener* listener);
        virtual ~E1OASStandbyServer();
    protected:
        E1BaseServerSessionMessageListener* _listener;
    protected:
        virtual B1BaseServerSession* createSession(B1ServerSocket* serverSocket) override;
    public:
        SEND_RESULT sendReplicaSnapshotRsp(int32 siteWorkerID, uint32 requestNumber, const E1OASMsgReplicaSnapshotRsp& rsp);
        SEND_RESULT sendPermitReplicaRsp(int32 siteWorkerID, uint32 requestNumber, const E1OASMsgPermitReplicaRsp& rsp);
        SEND_RESULT sendOperatorStateReplicaRsp(int32 siteWorkerID, uint32 requestNumber, const E1OASMsgOperatorStateReplicaRsp& rsp);
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_OAS_STANDBY_SERVER_H
