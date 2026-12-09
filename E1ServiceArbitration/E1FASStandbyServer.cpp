//
// E1FASStandbyServer.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1FASMsgEpochReplicaRsp.h"
#include "E1FASStandbyServer.h"

#include <E1Network/E1BaseServerSession.h>
#include <E1Service/E1ServerConfig.h>

using namespace Ella;

E1FASStandbyServer::E1FASStandbyServer(int32 maxAliveCount, int32 aliveInterval, E1BaseServerSessionMessageListener* listener)
    : E1BaseServer("FASStandby", maxAliveCount, aliveInterval)
    , _listener(listener)
    , _serverConfigLock()
    , _serverConfig()
{
}

E1FASStandbyServer::~E1FASStandbyServer()
{
}

int32 E1FASStandbyServer::implCheckHello(const E1BaseProtocol::DataHelloReq& hello, const B1String& peerAddress, int32* siteWorkerID, B1String* reason)
{
    std::shared_ptr<const E1ServerConfig> config;
    {
        B1AutoLock al(_serverConfigLock);
        config = _serverConfig;
    }
    if (config == nullptr) {
        reason->from("no server config");
        return E1BaseProtocol::HELLO_RESULT_NOT_REGISTERED;
    }
    return config->checkHello(hello, peerAddress, siteWorkerID, reason);
}

auto E1FASStandbyServer::createSession(B1ServerSocket* serverSocket) -> B1BaseServerSession*
{
    return new E1BaseServerSession(serverSocket, this, this, _maxAliveCount, _listener);
}

void E1FASStandbyServer::setServerConfig(std::shared_ptr<const E1ServerConfig> config)
{
    {
        B1AutoLock al(_serverConfigLock);
        _serverConfig = config;
    }
    recheckHello();
}

auto E1FASStandbyServer::sendEpochReplicaRsp(int32 siteWorkerID, uint32 requestNumber, const E1FASMsgEpochReplicaRsp& rsp) -> SEND_RESULT
{
    B1String json;
    if (rsp.composeToJson(&json) != true) {
        B1LOG("compose failed: site_worker_id[%d], %s", siteWorkerID, rsp.toString().cString());
        return SEND_RESULT_NETWORK_ERROR;
    }
    return sendTextMessageRsp(siteWorkerID, requestNumber, json);
}
