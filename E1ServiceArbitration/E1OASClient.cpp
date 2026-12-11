//
// E1OASClient.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1ACSMsgHeldPermitsReq.h"
#include "E1ACSMsgPermitReq.h"
#include "E1ACSMsgPermitReturnReq.h"
#include "E1OASClient.h"
#include "E1OASMsgRollCallRsp.h"

#include <E1Network/E1BaseClientSession.h>
#include <E1Network/E1BaseProtocol.h>

using namespace Ella;

E1OASClient::E1OASClient(int32 maxAliveCount, int32 aliveInterval, E1BaseClientSessionMessageListener* listener)
    : E1BaseClient("OAS", maxAliveCount, aliveInterval)
    , _listener(listener)
{
}

E1OASClient::~E1OASClient()
{
}

auto E1OASClient::createE1BaseClientSession(B1ClientSocket* clientSocket, void* param) -> B1BaseClientSession*
{
    return new E1BaseClientSession(clientSocket, this, this, _maxAliveCount, _listener);
}

uint32 E1OASClient::sendPermitReq(int32 handleID, const E1ACSMsgPermitReq& req, uint32 timeout)
{
    B1String json;
    if (req.composeToJson(&json) != true) {
        B1LOG("compose failed: handle_id[%d], %s", handleID, req.toString().cString());
        return E1BaseProtocol::REQUEST_NUMBER_NONE;
    }
    return sendTextMessageReq(handleID, json, timeout);
}

uint32 E1OASClient::sendPermitReturnReq(int32 handleID, const E1ACSMsgPermitReturnReq& req, uint32 timeout)
{
    B1String json;
    if (req.composeToJson(&json) != true) {
        B1LOG("compose failed: handle_id[%d], %s", handleID, req.toString().cString());
        return E1BaseProtocol::REQUEST_NUMBER_NONE;
    }
    return sendTextMessageReq(handleID, json, timeout);
}

uint32 E1OASClient::sendHeldPermitsReq(int32 handleID, const E1ACSMsgHeldPermitsReq& req, uint32 timeout)
{
    B1String json;
    if (req.composeToJson(&json) != true) {
        B1LOG("compose failed: handle_id[%d], %s", handleID, req.toString().cString());
        return E1BaseProtocol::REQUEST_NUMBER_NONE;
    }
    return sendTextMessageReq(handleID, json, timeout);
}

auto E1OASClient::sendRollCallRsp(int32 handleID, uint32 requestNumber, const E1OASMsgRollCallRsp& rsp) -> SEND_RESULT
{
    B1String json;
    if (rsp.composeToJson(&json) != true) {
        B1LOG("compose failed: handle_id[%d], %s", handleID, rsp.toString().cString());
        return SEND_RESULT_NETWORK_ERROR;
    }
    return sendTextMessageRsp(handleID, requestNumber, json);
}
