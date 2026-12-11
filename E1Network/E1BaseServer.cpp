//
// E1BaseServer.cpp
//
// Library: E1Network
// Package: E1Network
// Module:  E1Network
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Network.h"
#include "E1BasePacketMaker.h"
#include "E1BaseProtocol.h"
#include "E1BaseServer.h"
#include "E1BaseServerHandleManager.h"
#include "E1BaseServerSession.h"

#include <B1Network/B1BaseSessionManager.h>

#include <E1Base/E1Consts.h>

using namespace Ella;

E1BaseServer::E1BaseServer(B1String&& protocolName, int32 maxAliveCount, int32 aliveInterval)
    : B1BaseServer()
    , _protocolName(std::move(protocolName))
    , _maxAliveCount(maxAliveCount)
    , _aliveInterval(aliveInterval)
    , _handleManager(new E1BaseServerHandleManager())
    , _packetMaker()
    , _helloCheckCountLock()
    , _helloCheckCount(0)
    , _helloSiteWorkerID(E1Consts::ID_INVALID)
{
}

E1BaseServer::~E1BaseServer()
{
}

auto E1BaseServer::createPacketMaker() -> std::shared_ptr<E1BasePacketMaker>
{
    return std::make_shared<E1BasePacketMaker>();
}

int32 E1BaseServer::implCheckHello(const E1BaseProtocol::DataHelloReq& hello, const B1String& peerAddress, int32* siteWorkerID, B1String* reason)
{
    if (E1Consts::isValidID(hello._siteWorkerID) != true) {
        reason->from("no site_worker_id");
        return E1BaseProtocol::HELLO_RESULT_NOT_REGISTERED;
    }
    *siteWorkerID = hello._siteWorkerID;
    return E1BaseProtocol::HELLO_RESULT_ACCEPTED;
}

auto E1BaseServer::createSessionManager() -> std::shared_ptr<B1BaseSessionManager>
{
    return std::make_shared<B1BaseSessionManager>(_aliveInterval);
}

auto E1BaseServer::createSession(B1ServerSocket* serverSocket) -> B1BaseServerSession*
{
    return new E1BaseServerSession(serverSocket, this, this, _maxAliveCount);
}

int32 E1BaseServer::checkHello(const E1BaseProtocol::DataHelloReq& hello, const B1String& peerAddress, int32* siteWorkerID, B1String* reason)
{
    *siteWorkerID = E1Consts::ID_INVALID;
    if (hello._protocolName != _protocolName) {
        reason->format("protocol mismatch: requested[%s], server[%s]", hello._protocolName.cString(), _protocolName.cString());
        return E1BaseProtocol::HELLO_RESULT_PROTOCOL_MISMATCH;
    }
    const int32 result = implCheckHello(hello, peerAddress, siteWorkerID, reason);
    if (E1BaseProtocol::HELLO_RESULT_ACCEPTED == result && E1Consts::isValidID(*siteWorkerID) != true) {
        B1LOG("hello accepted without site_worker_id -> not accepted: worker_id[%s], address[%s]", hello._workerID.cString(), peerAddress.cString());
        reason->from("no site_worker_id");
        return E1BaseProtocol::HELLO_RESULT_NOT_REGISTERED;
    }
    return result;
}

void E1BaseServer::onHelloChecked(const E1BaseProtocol::DataHelloReq& hello, const B1String& peerAddress, int32 result, const B1String& reason, int32 siteWorkerID)
{
    implOnHelloChecked(hello, peerAddress, result, reason, siteWorkerID);
}

void E1BaseServer::onSessionDisconnected(int32 siteWorkerID)
{
    implOnSessionDisconnected(siteWorkerID);
}

void E1BaseServer::recheckHello()
{
    B1AutoLock al(_helloCheckCountLock);
    ++_helloCheckCount;
}

int32 E1BaseServer::helloCheckCount() const
{
    B1AutoLock al(_helloCheckCountLock);
    return _helloCheckCount;
}

void E1BaseServer::setHello(int32 siteWorkerID)
{
    _helloSiteWorkerID = siteWorkerID;
}

bool E1BaseServer::initialize(int32 port)
{
    _packetMaker = createPacketMaker();
    if (port < 1 || port > UINT16_MAX) {
        return false;
    }
    if (startup() != true) {
        return false;
    }
    if (accept(static_cast<uint16>(port)) != true) {
        return false;
    }
    return implInitialize();
}

void E1BaseServer::finalize()
{
    implFinalize();
    close();
    shutdown();
    _packetMaker.reset();
}

auto E1BaseServer::sendTextMessage(int32 siteWorkerID, const B1String& message) -> SEND_RESULT
{
    const int32 handleID = _handleManager->getServerHandleID(siteWorkerID);
    if (auto session = sessionManager()->getSessionByHandleID<E1BaseServerSession>(handleID)) {
        if (session->sendData(packetMaker()->makeDataTextMessage(message)) != true) {
            return SEND_RESULT_NETWORK_ERROR;
        }
        return SEND_RESULT_SUCCESS;
    }
    else {
        return SEND_RESULT_NO_SITE_WORKER_ID_FOUND;
    }
}

auto E1BaseServer::sendTextMessageBunch(int32 siteWorkerID, int32 index, int32 indexCount, const B1String& message) -> SEND_RESULT
{
    const int32 handleID = _handleManager->getServerHandleID(siteWorkerID);
    if (auto session = sessionManager()->getSessionByHandleID<E1BaseServerSession>(handleID)) {
        if (session->sendData(packetMaker()->makeDataTextMessageBunch(index, indexCount, message)) != true) {
            return SEND_RESULT_NETWORK_ERROR;
        }
        return SEND_RESULT_SUCCESS;
    }
    else {
        return SEND_RESULT_NO_SITE_WORKER_ID_FOUND;
    }
}

bool E1BaseServer::containsSiteWorkerID(int32 siteWorkerID) const
{
    return _handleManager->containsSiteWorkerID(siteWorkerID);
}

void E1BaseServer::sendTextMessageToAllSessions(const B1String& message, std::set<int32>* sentSiteWorkerIDs)
{
    auto sessions = sessionManager()->getAllSessions();
    if (sessions.empty()) {
        return;
    }
    auto packet = packetMaker()->makeDataTextMessage(message);
    for (const auto& sessionsPair : sessions) {
        if (auto session = std::dynamic_pointer_cast<E1BaseServerSession>(sessionsPair.second._session)) {
            if (session->isHelloAccepted() != true) {
                continue;
            }
            if (session->sendData(packet)) {
                if (sentSiteWorkerIDs) {
                    sentSiteWorkerIDs->insert(session->siteWorkerID());
                }
            }
            else {
                B1LOG("send all server sesssion failed: site_worker_id[%d]", session->siteWorkerID());
            }
        }
        else {
            B1LOG("invalid session found in send all server sessions");
        }
    }
}

auto E1BaseServer::sendBinary(int32 siteWorkerID, int32 index, int32 indexCount, const std::vector<uint8>& binaryData) -> SEND_RESULT
{
    const int32 handleID = _handleManager->getServerHandleID(siteWorkerID);
    if (auto session = sessionManager()->getSessionByHandleID<E1BaseServerSession>(handleID)) {
        if (session->sendData(packetMaker()->makeDataBinary(index, indexCount, binaryData)) != true) {
            return SEND_RESULT_NETWORK_ERROR;
        }
        return SEND_RESULT_SUCCESS;
    }
    else {
        return SEND_RESULT_NO_SITE_WORKER_ID_FOUND;
    }
}

uint32 E1BaseServer::sendTextMessageReq(int32 siteWorkerID, const B1String& message, uint32 timeout)
{
    const int32 handleID = _handleManager->getServerHandleID(siteWorkerID);
    if (auto session = sessionManager()->getSessionByHandleID<E1BaseServerSession>(handleID)) {
        return session->sendTextMessageReq(message, timeout);
    }
    return E1BaseProtocol::REQUEST_NUMBER_NONE;
}

auto E1BaseServer::sendTextMessageRsp(int32 siteWorkerID, uint32 requestNumber, const B1String& message) -> SEND_RESULT
{
    const int32 handleID = _handleManager->getServerHandleID(siteWorkerID);
    if (auto session = sessionManager()->getSessionByHandleID<E1BaseServerSession>(handleID)) {
        if (session->sendTextMessageRsp(requestNumber, message) != true) {
            return SEND_RESULT_NETWORK_ERROR;
        }
        return SEND_RESULT_SUCCESS;
    }
    else {
        return SEND_RESULT_NO_SITE_WORKER_ID_FOUND;
    }
}
