//
// E1OASStandbyServer.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1OASMsgOperatorStateReplicaRsp.h"
#include "E1OASMsgPermitReplicaRsp.h"
#include "E1OASMsgReplicaSnapshotRsp.h"
#include "E1OASStandbyServer.h"

#include <E1Network/E1BaseServerSession.h>

using namespace Ella;

E1OASStandbyServer::E1OASStandbyServer(int32 maxAliveCount, int32 aliveInterval, E1BaseServerSessionMessageListener* listener)
    : E1RegisteredWorkerServer("OASStandby", maxAliveCount, aliveInterval)
    , _listener(listener)
{
}

E1OASStandbyServer::~E1OASStandbyServer()
{
}

auto E1OASStandbyServer::createSession(B1ServerSocket* serverSocket) -> B1BaseServerSession*
{
    return new E1BaseServerSession(serverSocket, this, this, _maxAliveCount, _listener);
}

auto E1OASStandbyServer::sendReplicaSnapshotRsp(int32 siteWorkerID, uint32 requestNumber, const E1OASMsgReplicaSnapshotRsp& rsp) -> SEND_RESULT
{
    B1String json;
    if (rsp.composeToJson(&json) != true) {
        B1LOG("compose failed: site_worker_id[%d], %s", siteWorkerID, rsp.toString().cString());
        return SEND_RESULT_NETWORK_ERROR;
    }
    return sendTextMessageRsp(siteWorkerID, requestNumber, json);
}

auto E1OASStandbyServer::sendPermitReplicaRsp(int32 siteWorkerID, uint32 requestNumber, const E1OASMsgPermitReplicaRsp& rsp) -> SEND_RESULT
{
    B1String json;
    if (rsp.composeToJson(&json) != true) {
        B1LOG("compose failed: site_worker_id[%d], %s", siteWorkerID, rsp.toString().cString());
        return SEND_RESULT_NETWORK_ERROR;
    }
    return sendTextMessageRsp(siteWorkerID, requestNumber, json);
}

auto E1OASStandbyServer::sendOperatorStateReplicaRsp(int32 siteWorkerID, uint32 requestNumber, const E1OASMsgOperatorStateReplicaRsp& rsp) -> SEND_RESULT
{
    B1String json;
    if (rsp.composeToJson(&json) != true) {
        B1LOG("compose failed: site_worker_id[%d], %s", siteWorkerID, rsp.toString().cString());
        return SEND_RESULT_NETWORK_ERROR;
    }
    return sendTextMessageRsp(siteWorkerID, requestNumber, json);
}
