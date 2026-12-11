//
// E1BaseClient.cpp
//
// Library: E1Network
// Package: E1Network
// Module:  E1Network
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Network.h"
#include "E1BaseClient.h"
#include "E1BaseClientSession.h"
#include "E1BasePacketMaker.h"
#include "E1BaseProtocol.h"

#include <B1Network/B1BaseSessionManager.h>

#include <E1Base/E1Consts.h>

using namespace Ella;

E1BaseClient::E1BaseClient(B1String&& protocolName, int32 maxAliveCount, int32 aliveInterval)
    : B1BaseClient()
    , _protocolName(std::move(protocolName))
    , _maxAliveCount(maxAliveCount)
    , _aliveInterval(aliveInterval)
    , _packetMaker()
    , _helloLock()
    , _helloSiteWorkerID(E1Consts::ID_INVALID)
    , _helloBuildNum(0)
    , _helloWorkerID()
{
}

E1BaseClient::~E1BaseClient()
{
}

auto E1BaseClient::createPacketMaker() -> std::shared_ptr<E1BasePacketMaker>
{
    return std::make_shared<E1BasePacketMaker>();
}

auto E1BaseClient::createE1BaseClientSession(B1ClientSocket* clientSocket, void* param) -> B1BaseClientSession*
{
    return new E1BaseClientSession(clientSocket, this, this, _maxAliveCount);
}

auto E1BaseClient::createSessionManager() -> std::shared_ptr<B1BaseSessionManager>
{
    return std::make_shared<B1BaseSessionManager>(_aliveInterval);
}

auto E1BaseClient::createSession(B1ClientSocket* clientSocket, void* param) -> B1BaseClientSession*
{
    return createE1BaseClientSession(clientSocket, param);
}

int32 E1BaseClient::connectionStatus(int32 handleID) const
{
    if (auto session = sessionManager()->getBaseSessionByHandleID(handleID)) {
        return session->currentConnectionStatus();
    }
    else {
        return B1BaseSession::STATUS_NONE;
    }
}

void E1BaseClient::setHello(int32 siteWorkerID, B1String&& workerID, int32 buildNum)
{
    B1AutoLock al(_helloLock);
    _helloSiteWorkerID = siteWorkerID;
    _helloWorkerID = std::move(workerID);
    _helloBuildNum = buildNum;
}

auto E1BaseClient::helloReq() const -> E1BaseProtocol::DataHelloReq
{
    E1BaseProtocol::DataHelloReq hello;
    {
        B1AutoLock al(_helloLock);
        hello._siteWorkerID = _helloSiteWorkerID;
        hello._buildNum = _helloBuildNum;
        hello._workerID = _helloWorkerID.copy();
    }
    hello._protocolName = _protocolName.copy();
    return hello;
}

bool E1BaseClient::initialize()
{
    _packetMaker = createPacketMaker();
    if (startup() != true) {
        return false;
    }
    srand((unsigned int)time(nullptr));
    return implInitialize();
}

void E1BaseClient::finalize()
{
    implFinalize();
    shutdown();
    _packetMaker.reset();
}

bool E1BaseClient::connect(const B1String& address, uint16 port, int32 handleID, void* param)
{
    auto clientHandle = B1BaseClient::connect(address.copy(), port, param, handleID);
    if (nullptr == clientHandle) {
        B1LOG("unable to connect: address[%s], port[%d], handle_id[%d], protocol[%s]", address.cString(), port, handleID, _protocolName.cString());
        return false;
    }
    return true;
}

bool E1BaseClient::isConnected(int32 handleID, int32* reason) const
{
    if (auto session = sessionManager()->getBaseSessionByHandleID(handleID)) {
        return session->isConnected();
    }
    else {
        if (reason) {
            *reason = SEND_RESULT_NO_HANDLE_ID_FOUND;
        }
        return false;
    }
}

bool E1BaseClient::isHelloAccepted(int32 handleID) const
{
    if (auto session = sessionManager()->getSessionByHandleID<E1BaseClientSession>(handleID)) {
        return session->isConnected() && session->isHelloAccepted();
    }
    return false;
}

int32 E1BaseClient::peerSiteWorkerID(int32 handleID) const
{
    if (auto session = sessionManager()->getSessionByHandleID<E1BaseClientSession>(handleID)) {
        if (session->isConnected() && session->isHelloAccepted()) {
            return session->peerSiteWorkerID();
        }
    }
    return E1Consts::ID_INVALID;
}

auto E1BaseClient::sendTextMessage(int32 handleID, const B1String& message, bool isEssential) -> SEND_RESULT
{
    if (auto session = sessionManager()->getSessionByHandleID<E1BaseClientSession>(handleID)) {
        if (session->trySendData(packetMaker()->makeDataTextMessage(message), isEssential)) {
            return SEND_RESULT_SUCCESS;
        }
        if (isEssential) {
            return SEND_RESULT_QUEUED;
        }
        return session->isHelloAccepted() ? SEND_RESULT_NETWORK_ERROR : SEND_RESULT_HELLO_NOT_ACCEPTED;
    }
    else {
        return SEND_RESULT_NO_HANDLE_ID_FOUND;
    }
}

auto E1BaseClient::sendTextMessageBunch(int32 handleID, int32 index, int32 indexCount, const B1String& message) -> SEND_RESULT
{
    if (auto session = sessionManager()->getSessionByHandleID<E1BaseClientSession>(handleID)) {
        if (session->isHelloAccepted() != true) {
            return SEND_RESULT_HELLO_NOT_ACCEPTED;
        }
        if (session->sendData(packetMaker()->makeDataTextMessageBunch(index, indexCount, message)) != true) {
            return SEND_RESULT_NETWORK_ERROR;
        }
        return SEND_RESULT_SUCCESS;
    }
    else {
        return SEND_RESULT_NO_HANDLE_ID_FOUND;
    }
}

void E1BaseClient::sendTextMessageToAllSessions(const B1String& message, std::set<int32>* sentHandleIDs)
{
    auto sessions = sessionManager()->getAllSessions();
    if (sessions.empty()) {
        return;
    }
    auto packet = _packetMaker->makeDataTextMessage(message);
    for (const auto& sessionsPair : sessions) {
        if (auto session = std::dynamic_pointer_cast<E1BaseClientSession>(sessionsPair.second._session)) {
            if (session->isHelloAccepted() != true) {
                continue;
            }
            if (session->sendData(packet)) {
                if (sentHandleIDs) {
                    sentHandleIDs->insert(session->sessionHandleID());
                }
            }
            else {
                B1LOG("send all client sesssions failed: handle_id[%d]", session->sessionHandleID());
            }
        }
        else {
            B1LOG("invalid session found in send all client sessions");
        }
    }
}

auto E1BaseClient::sendBinary(int32 handleID, int32 index, int32 indexCount, const std::vector<uint8>& binaryData) -> SEND_RESULT
{
    if (auto session = sessionManager()->getSessionByHandleID<E1BaseClientSession>(handleID)) {
        if (session->isHelloAccepted() != true) {
            return SEND_RESULT_HELLO_NOT_ACCEPTED;
        }
        if (session->sendData(packetMaker()->makeDataBinary(index, indexCount, binaryData)) != true) {
            return SEND_RESULT_NETWORK_ERROR;
        }
        return SEND_RESULT_SUCCESS;
    }
    else {
        return SEND_RESULT_NO_HANDLE_ID_FOUND;
    }
}

uint32 E1BaseClient::sendTextMessageReq(int32 handleID, const B1String& message, uint32 timeout)
{
    if (auto session = sessionManager()->getSessionByHandleID<E1BaseClientSession>(handleID)) {
        if (session->isHelloAccepted() != true) {
            return E1BaseProtocol::REQUEST_NUMBER_NONE;
        }
        return session->sendTextMessageReq(message, timeout);
    }
    return E1BaseProtocol::REQUEST_NUMBER_NONE;
}

auto E1BaseClient::sendTextMessageRsp(int32 handleID, uint32 requestNumber, const B1String& message) -> SEND_RESULT
{
    if (auto session = sessionManager()->getSessionByHandleID<E1BaseClientSession>(handleID)) {
        if (session->isHelloAccepted() != true) {
            return SEND_RESULT_HELLO_NOT_ACCEPTED;
        }
        if (session->sendTextMessageRsp(requestNumber, message) != true) {
            return SEND_RESULT_NETWORK_ERROR;
        }
        return SEND_RESULT_SUCCESS;
    }
    else {
        return SEND_RESULT_NO_HANDLE_ID_FOUND;
    }
}
