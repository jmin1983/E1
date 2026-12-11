//
// E1FASStandbyClient.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1FASMsgEpochReplicaReq.h"
#include "E1FASStandbyClient.h"

#include <E1Message/E1NotifiableObject.h>
#include <E1Network/E1BaseClientSession.h>
#include <E1Network/E1BaseProtocol.h>

using namespace Ella;

E1FASStandbyClient::E1FASStandbyClient(int32 maxAliveCount, int32 aliveInterval, E1BaseClientSessionMessageListener* listener)
    : E1BaseClient("FASStandby", maxAliveCount, aliveInterval)
    , _listener(listener)
{
}

E1FASStandbyClient::~E1FASStandbyClient()
{
}

auto E1FASStandbyClient::createE1BaseClientSession(B1ClientSocket* clientSocket, void* param) -> B1BaseClientSession*
{
    return new E1BaseClientSession(clientSocket, this, this, _maxAliveCount, _listener);
}

auto E1FASStandbyClient::sendSiteInfoItem(int32 handleID, const E1NotifiableObject& item) -> SEND_RESULT
{
    B1String message = item.toMessage();
    if (message.isEmpty()) {
        B1LOG("compose failed: handle_id[%d]", handleID);
        return SEND_RESULT_NETWORK_ERROR;
    }
    return sendTextMessage(handleID, message);
}

uint32 E1FASStandbyClient::sendEpochReplicaReq(int32 handleID, const E1FASMsgEpochReplicaReq& req, uint32 timeout)
{
    B1String json;
    if (req.composeToJson(&json) != true) {
        B1LOG("compose failed: handle_id[%d], %s", handleID, req.toString().cString());
        return E1BaseProtocol::REQUEST_NUMBER_NONE;
    }
    return sendTextMessageReq(handleID, json, timeout);
}
