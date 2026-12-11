//
// E1OASServer.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1ACSMsgHeldPermitsRsp.h"
#include "E1ACSMsgPermitReturnRsp.h"
#include "E1ACSMsgPermitRsp.h"
#include "E1OASMsgLeaderActiveNtf.h"
#include "E1OASMsgRollCallReq.h"
#include "E1OASServer.h"

#include <E1Network/E1BaseProtocol.h>
#include <E1Network/E1BaseServerSession.h>

using namespace Ella;

E1OASServer::E1OASServer(int32 maxAliveCount, int32 aliveInterval, E1BaseServerSessionMessageListener* listener)
    : E1RegisteredWorkerServer("OAS", maxAliveCount, aliveInterval)
    , _listener(listener)
{
}

E1OASServer::~E1OASServer()
{
}

auto E1OASServer::createSession(B1ServerSocket* serverSocket) -> B1BaseServerSession*
{
    return new E1BaseServerSession(serverSocket, this, this, _maxAliveCount, _listener);
}

auto E1OASServer::sendPermitRsp(int32 siteWorkerID, uint32 requestNumber, const E1ACSMsgPermitRsp& rsp) -> SEND_RESULT
{
    B1String json;
    if (rsp.composeToJson(&json) != true) {
        B1LOG("compose failed: site_worker_id[%d], %s", siteWorkerID, rsp.toString().cString());
        return SEND_RESULT_NETWORK_ERROR;
    }
    return sendTextMessageRsp(siteWorkerID, requestNumber, json);
}

auto E1OASServer::sendPermitReturnRsp(int32 siteWorkerID, uint32 requestNumber, const E1ACSMsgPermitReturnRsp& rsp) -> SEND_RESULT
{
    B1String json;
    if (rsp.composeToJson(&json) != true) {
        B1LOG("compose failed: site_worker_id[%d], %s", siteWorkerID, rsp.toString().cString());
        return SEND_RESULT_NETWORK_ERROR;
    }
    return sendTextMessageRsp(siteWorkerID, requestNumber, json);
}

auto E1OASServer::sendHeldPermitsRsp(int32 siteWorkerID, uint32 requestNumber, const E1ACSMsgHeldPermitsRsp& rsp) -> SEND_RESULT
{
    B1String json;
    if (rsp.composeToJson(&json) != true) {
        B1LOG("compose failed: site_worker_id[%d], %s", siteWorkerID, rsp.toString().cString());
        return SEND_RESULT_NETWORK_ERROR;
    }
    return sendTextMessageRsp(siteWorkerID, requestNumber, json);
}

uint32 E1OASServer::sendRollCallReq(int32 siteWorkerID, const E1OASMsgRollCallReq& req, uint32 timeout)
{
    B1String json;
    if (req.composeToJson(&json) != true) {
        B1LOG("compose failed: site_worker_id[%d], %s", siteWorkerID, req.toString().cString());
        return E1BaseProtocol::REQUEST_NUMBER_NONE;
    }
    return sendTextMessageReq(siteWorkerID, json, timeout);
}

void E1OASServer::sendLeaderActiveNtfToAllSessions(const E1OASMsgLeaderActiveNtf& ntf)
{
    B1String json;
    if (ntf.composeToJson(&json) != true) {
        B1LOG("compose failed: %s", ntf.toString().cString());
        return;
    }
    sendTextMessageToAllSessions(json);
}
