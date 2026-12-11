//
// E1FASServer.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1FASMsgEpochReq.h"
#include "E1FASMsgReplicaStateReq.h"
#include "E1FASServer.h"
#include "E1OASMsgSiteInfoRsp.h"
#include "E1OASMsgStandbyExcludeRsp.h"

#include <E1Message/E1NotifiableObject.h>
#include <E1Network/E1BaseProtocol.h>
#include <E1Network/E1BaseServerSession.h>

using namespace Ella;

E1FASServer::E1FASServer(int32 maxAliveCount, int32 aliveInterval, E1BaseServerSessionMessageListener* listener)
    : E1RegisteredWorkerServer("FAS", maxAliveCount, aliveInterval)
    , _listener(listener)
{
}

E1FASServer::~E1FASServer()
{
}

auto E1FASServer::createSession(B1ServerSocket* serverSocket) -> B1BaseServerSession*
{
    return new E1BaseServerSession(serverSocket, this, this, _maxAliveCount, _listener);
}

auto E1FASServer::sendSiteInfoRsp(int32 siteWorkerID, uint32 requestNumber, const E1OASMsgSiteInfoRsp& rsp) -> SEND_RESULT
{
    B1String json;
    if (rsp.composeToJson(&json) != true) {
        B1LOG("compose failed: site_worker_id[%d], %s", siteWorkerID, rsp.toString().cString());
        return SEND_RESULT_NETWORK_ERROR;
    }
    return sendTextMessageRsp(siteWorkerID, requestNumber, json);
}

auto E1FASServer::sendStandbyExcludeRsp(int32 siteWorkerID, uint32 requestNumber, const E1OASMsgStandbyExcludeRsp& rsp) -> SEND_RESULT
{
    B1String json;
    if (rsp.composeToJson(&json) != true) {
        B1LOG("compose failed: site_worker_id[%d], %s", siteWorkerID, rsp.toString().cString());
        return SEND_RESULT_NETWORK_ERROR;
    }
    return sendTextMessageRsp(siteWorkerID, requestNumber, json);
}

uint32 E1FASServer::sendEpochReq(int32 siteWorkerID, const E1FASMsgEpochReq& req, uint32 timeout)
{
    B1String json;
    if (req.composeToJson(&json) != true) {
        B1LOG("compose failed: site_worker_id[%d], %s", siteWorkerID, req.toString().cString());
        return E1BaseProtocol::REQUEST_NUMBER_NONE;
    }
    return sendTextMessageReq(siteWorkerID, json, timeout);
}

uint32 E1FASServer::sendReplicaStateReq(int32 siteWorkerID, const E1FASMsgReplicaStateReq& req, uint32 timeout)
{
    B1String json;
    if (req.composeToJson(&json) != true) {
        B1LOG("compose failed: site_worker_id[%d], %s", siteWorkerID, req.toString().cString());
        return E1BaseProtocol::REQUEST_NUMBER_NONE;
    }
    return sendTextMessageReq(siteWorkerID, json, timeout);
}

auto E1FASServer::sendSiteInfoItem(int32 siteWorkerID, const E1NotifiableObject& item) -> SEND_RESULT
{
    B1String message = item.toMessage();
    if (message.isEmpty()) {
        B1LOG("compose failed: site_worker_id[%d]", siteWorkerID);
        return SEND_RESULT_NETWORK_ERROR;
    }
    return sendTextMessage(siteWorkerID, message);
}
