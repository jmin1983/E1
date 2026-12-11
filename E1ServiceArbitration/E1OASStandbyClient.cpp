//
// E1OASStandbyClient.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1OASMsgOperatorStateReplicaReq.h"
#include "E1OASMsgPermitReplicaReq.h"
#include "E1OASMsgPermitReturnReplicaNtf.h"
#include "E1OASMsgReplicaSnapshotReq.h"
#include "E1OASStandbyClient.h"

#include <E1Network/E1BaseClientSession.h>
#include <E1Network/E1BaseProtocol.h>

using namespace Ella;

E1OASStandbyClient::E1OASStandbyClient(int32 maxAliveCount, int32 aliveInterval, E1BaseClientSessionMessageListener* listener)
    : E1BaseClient("OASStandby", maxAliveCount, aliveInterval)
    , _listener(listener)
{
}

E1OASStandbyClient::~E1OASStandbyClient()
{
}

auto E1OASStandbyClient::createE1BaseClientSession(B1ClientSocket* clientSocket, void* param) -> B1BaseClientSession*
{
    return new E1BaseClientSession(clientSocket, this, this, _maxAliveCount, _listener);
}

uint32 E1OASStandbyClient::sendReplicaSnapshotReq(int32 handleID, const E1OASMsgReplicaSnapshotReq& req, uint32 timeout)
{
    B1String json;
    if (req.composeToJson(&json) != true) {
        B1LOG("compose failed: handle_id[%d], %s", handleID, req.toString().cString());
        return E1BaseProtocol::REQUEST_NUMBER_NONE;
    }
    return sendTextMessageReq(handleID, json, timeout);
}

uint32 E1OASStandbyClient::sendPermitReplicaReq(int32 handleID, const E1OASMsgPermitReplicaReq& req, uint32 timeout)
{
    B1String json;
    if (req.composeToJson(&json) != true) {
        B1LOG("compose failed: handle_id[%d], %s", handleID, req.toString().cString());
        return E1BaseProtocol::REQUEST_NUMBER_NONE;
    }
    return sendTextMessageReq(handleID, json, timeout);
}

uint32 E1OASStandbyClient::sendOperatorStateReplicaReq(int32 handleID, const E1OASMsgOperatorStateReplicaReq& req, uint32 timeout)
{
    B1String json;
    if (req.composeToJson(&json) != true) {
        B1LOG("compose failed: handle_id[%d], %s", handleID, req.toString().cString());
        return E1BaseProtocol::REQUEST_NUMBER_NONE;
    }
    return sendTextMessageReq(handleID, json, timeout);
}

auto E1OASStandbyClient::sendPermitReturnReplicaNtf(int32 handleID, const E1OASMsgPermitReturnReplicaNtf& ntf) -> SEND_RESULT
{
    B1String json;
    if (ntf.composeToJson(&json) != true) {
        B1LOG("compose failed: handle_id[%d], %s", handleID, ntf.toString().cString());
        return SEND_RESULT_NETWORK_ERROR;
    }
    return sendTextMessage(handleID, json);
}
