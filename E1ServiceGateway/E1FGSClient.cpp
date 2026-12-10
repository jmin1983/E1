//
// E1FGSClient.cpp
//
// Library: E1ServiceGateway
// Package: E1ServiceGateway
// Module:  E1ServiceGateway
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceGateway.h"
#include "E1FGSClient.h"

#include <E1Message/E1BaseMessage.h>
#include <E1Network/E1BaseClientSession.h>

using namespace Ella;

E1FGSClient::E1FGSClient(int32 maxAliveCount, int32 aliveInterval, E1BaseClientSessionMessageListener* listener)
    : E1BaseClient("FGS", maxAliveCount, aliveInterval)
    , _listener(listener)
{
}

E1FGSClient::~E1FGSClient()
{
}

auto E1FGSClient::createE1BaseClientSession(B1ClientSocket* clientSocket, void* param) -> B1BaseClientSession*
{
    return new E1BaseClientSession(clientSocket, this, this, _maxAliveCount, _listener);
}

auto E1FGSClient::sendMessage(int32 handleID, const E1BaseMessage& message, bool isEssential) -> SEND_RESULT
{
    B1String json;
    if (message.composeToJson(&json) != true) {
        B1LOG("compose failed: handle_id[%d], %s", handleID, message.toString().cString());
        return SEND_RESULT_NETWORK_ERROR;
    }
    return sendTextMessage(handleID, json, isEssential);
}

auto E1FGSClient::sendMessageRsp(int32 handleID, uint32 requestNumber, const E1BaseMessageRsp& message) -> SEND_RESULT
{
    B1String json;
    if (message.composeToJson(&json) != true) {
        B1LOG("compose failed: handle_id[%d], %s", handleID, message.toString().cString());
        return SEND_RESULT_NETWORK_ERROR;
    }
    return sendTextMessageRsp(handleID, requestNumber, json);
}
