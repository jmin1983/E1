//
// E1FASClient.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1FASClient.h"
#include "E1FASMsgEpochRsp.h"
#include "E1FASMsgReplicaStateRsp.h"
#include "E1OASMsgSiteInfoReq.h"
#include "E1OASMsgStandbyExcludeReq.h"

#include <E1Network/E1BaseClientSession.h>
#include <E1Network/E1BaseProtocol.h>

using namespace Ella;

E1FASClient::E1FASClient(int32 maxAliveCount, int32 aliveInterval, E1BaseClientSessionMessageListener* listener)
    : E1BaseClient("FAS", maxAliveCount, aliveInterval)
    , _listener(listener)
{
}

E1FASClient::~E1FASClient()
{
}

auto E1FASClient::createE1BaseClientSession(B1ClientSocket* clientSocket, void* param) -> B1BaseClientSession*
{
    return new E1BaseClientSession(clientSocket, this, this, _maxAliveCount, _listener);
}

uint32 E1FASClient::sendSiteInfoReq(int32 handleID, const E1OASMsgSiteInfoReq& req, uint32 timeout)
{
    B1String json;
    if (req.composeToJson(&json) != true) {
        B1LOG("compose failed: %s", req.toString().cString());
        return E1BaseProtocol::REQUEST_NUMBER_NONE;
    }
    return sendTextMessageReq(handleID, json, timeout);
}

uint32 E1FASClient::sendStandbyExcludeReq(int32 handleID, const E1OASMsgStandbyExcludeReq& req, uint32 timeout)
{
    B1String json;
    if (req.composeToJson(&json) != true) {
        B1LOG("compose failed: %s", req.toString().cString());
        return E1BaseProtocol::REQUEST_NUMBER_NONE;
    }
    return sendTextMessageReq(handleID, json, timeout);
}

auto E1FASClient::sendEpochRsp(int32 handleID, uint32 requestNumber, const E1FASMsgEpochRsp& rsp) -> SEND_RESULT
{
    B1String json;
    if (rsp.composeToJson(&json) != true) {
        B1LOG("compose failed: handle_id[%d], %s", handleID, rsp.toString().cString());
        return SEND_RESULT_NETWORK_ERROR;
    }
    return sendTextMessageRsp(handleID, requestNumber, json);
}

auto E1FASClient::sendReplicaStateRsp(int32 handleID, uint32 requestNumber, const E1FASMsgReplicaStateRsp& rsp) -> SEND_RESULT
{
    B1String json;
    if (rsp.composeToJson(&json) != true) {
        B1LOG("compose failed: handle_id[%d], %s", handleID, rsp.toString().cString());
        return SEND_RESULT_NETWORK_ERROR;
    }
    return sendTextMessageRsp(handleID, requestNumber, json);
}
