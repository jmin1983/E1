//
// E1FGSServer.cpp
//
// Library: E1ServiceGateway
// Package: E1ServiceGateway
// Module:  E1ServiceGateway
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceGateway.h"
#include "E1FGSServer.h"

#include <E1Message/E1BaseMessage.h>
#include <E1Network/E1BaseProtocol.h>
#include <E1Network/E1BaseServerSession.h>

using namespace Ella;

E1FGSServer::E1FGSServer(int32 maxAliveCount, int32 aliveInterval, E1BaseServerSessionMessageListener* listener)
    : E1RegisteredWorkerServer("FGS", maxAliveCount, aliveInterval)
    , _listener(listener)
{
}

E1FGSServer::~E1FGSServer()
{
}

auto E1FGSServer::createSession(B1ServerSocket* serverSocket) -> B1BaseServerSession*
{
    return new E1BaseServerSession(serverSocket, this, this, _maxAliveCount, _listener);
}

auto E1FGSServer::sendMessage(int32 siteWorkerID, const E1BaseMessage& message) -> SEND_RESULT
{
    B1String json;
    if (message.composeToJson(&json) != true) {
        B1LOG("compose failed: site_worker_id[%d], %s", siteWorkerID, message.toString().cString());
        return SEND_RESULT_NETWORK_ERROR;
    }
    return sendTextMessage(siteWorkerID, json);
}

uint32 E1FGSServer::sendMessageReq(int32 siteWorkerID, const E1BaseMessageReq& message, uint32 timeout)
{
    B1String json;
    if (message.composeToJson(&json) != true) {
        B1LOG("compose failed: site_worker_id[%d], %s", siteWorkerID, message.toString().cString());
        return E1BaseProtocol::REQUEST_NUMBER_NONE;
    }
    return sendTextMessageReq(siteWorkerID, json, timeout);
}

auto E1FGSServer::sendMessageRsp(int32 siteWorkerID, uint32 requestNumber, const E1BaseMessageRsp& message) -> SEND_RESULT
{
    B1String json;
    if (message.composeToJson(&json) != true) {
        B1LOG("compose failed: site_worker_id[%d], %s", siteWorkerID, message.toString().cString());
        return SEND_RESULT_NETWORK_ERROR;
    }
    return sendTextMessageRsp(siteWorkerID, requestNumber, json);
}
