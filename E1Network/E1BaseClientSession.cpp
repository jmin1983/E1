//
// E1BaseClientSession.cpp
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
#include "E1BaseClientSessionMessageListener.h"
#include "E1BasePacketMaker.h"
#include "E1BaseProtocol.h"

#include <B1Base/B1TickUtil.h>

#include <E1Base/E1Consts.h>

using namespace Ella;

E1BaseClientSession::E1BaseClientSession(B1ClientSocket* clientSocket, B1BaseClientSessionListener* listener, E1BaseClient* owner, int32 maxAliveCount,
                                         E1BaseClientSessionMessageListener* messageListener, size_t defaultBufferSize)
    : E1BasePacketAnalyzer(defaultBufferSize)
    , B1ArrayBufferClientSession(clientSocket, listener)
    , _maxAliveCount(maxAliveCount)
    , _aliveCheckCount(0)
    , _lastReconnectTick(0)
    , _nextReconnectInterval(generateNextReconnectInterval())
    , _helloResult(E1BaseProtocol::HELLO_RESULT_NOT_CHECKED)
    , _peerSiteWorkerID(E1Consts::ID_INVALID)
    , _owner(owner)
    , _messageListener(messageListener)
{
}

E1BaseClientSession::~E1BaseClientSession()
{
}

void E1BaseClientSession::implOnProtocolTypeAliveCheck()
{
    resetAliveCheckCount();
}

void E1BaseClientSession::implOnProtocolTypeHelloRsp(E1BaseProtocol::DataHelloRsp&& hello)
{
    resetAliveCheckCount();
    B1LOG("hello result received: handle_id[%d], result[%d], peer_site_worker_id[%d], reason[%s]", sessionHandleID(), hello._result, hello._siteWorkerID, hello._reason.cString());
    _peerSiteWorkerID = E1BaseProtocol::HELLO_RESULT_ACCEPTED == hello._result ? hello._siteWorkerID : static_cast<int32>(E1Consts::ID_INVALID);
    _helloResult = hello._result;
    if (isHelloAccepted()) {
        sendEssentialMessages();
    }
    if (_messageListener) {
        _messageListener->onClientSessionHelloResult(sessionHandleID(), hello._result, hello._reason);
    }
}

void E1BaseClientSession::implOnProtocolTypeTextMessage(B1String&& message)
{
    resetAliveCheckCount();
    if (_messageListener) {
        _messageListener->onRecvClientDataTextMessage(sessionHandleID(), _peerSiteWorkerID, std::move(message));
    }
}

void E1BaseClientSession::implOnProtocolTypeTextMessageBunch(int32 index, int32 indexCount, B1String&& message)
{
    resetAliveCheckCount();
    if (_messageListener) {
        _messageListener->onRecvClientDataTextMessageBunch(sessionHandleID(), _peerSiteWorkerID, index, indexCount, std::move(message));
    }
}

void E1BaseClientSession::implOnProtocolTypeBinary(int32 index, int32 indexCount, std::vector<uint8>&& binaryData)
{
    resetAliveCheckCount();
    if (_messageListener) {
        _messageListener->onRecvClientDataBinary(sessionHandleID(), _peerSiteWorkerID, index, indexCount, std::move(binaryData));
    }
}

void E1BaseClientSession::implOnProtocolTypeTextMessageReq(uint32 requestNumber, B1String&& message)
{
    resetAliveCheckCount();
    if (_messageListener) {
        _messageListener->onRecvClientDataTextMessageReq(sessionHandleID(), _peerSiteWorkerID, requestNumber, std::move(message));
    }
}

void E1BaseClientSession::implOnProtocolTypeTextMessageRsp(uint32 requestNumber, B1String&& message)
{
    resetAliveCheckCount();
    if (_requestManager.removeRequest(requestNumber) != true) {
        B1LOG("response of no waiting request ignored: handle_id[%d], request_number[%u]", sessionHandleID(), requestNumber);
        return;
    }
    if (_messageListener) {
        _messageListener->onClientSessionRequestResult(sessionHandleID(), requestNumber, E1BaseProtocol::REQUEST_RESULT_SUCCESS, std::move(message));
    }
}

void E1BaseClientSession::onReadComplete(uint8* data, size_t dataSize)
{
    if (analyzeData(data, dataSize) != true) {
        disconnect();
    }
}

void E1BaseClientSession::implOnConnect()
{
    B1LOG("session connected -> clear buffer: handle_id[%d]", sessionHandleID());
    resetAliveCheckCount();
    _helloResult = E1BaseProtocol::HELLO_RESULT_NOT_CHECKED;
    _peerSiteWorkerID = E1Consts::ID_INVALID;
    clearBuffer();
    B1ArrayBufferClientSession::implOnConnect();
}

void E1BaseClientSession::implOnDisconnected(int32 reason)
{
    notifyRequestResults(_requestManager.removeAllRequests(), E1BaseProtocol::REQUEST_RESULT_DISCONNECTED);
    if (_messageListener) {
        _messageListener->onClientSessionDisconnected(sessionHandleID());
    }
    B1ArrayBufferClientSession::implOnDisconnected(reason);
}

void E1BaseClientSession::implProcessConnected(bool firstConnectedProcess)
{
    if (firstConnectedProcess) {
        auto hello = owner()->helloReq();
        B1LOG("send hello: handle_id[%d], site_worker_id[%d], worker_id[%s], protocol[%s], build_num[%d]",
              sessionHandleID(), hello._siteWorkerID, hello._workerID.cString(), hello._protocolName.cString(), hello._buildNum);
        sendData(packetMaker()->makeDataHelloReq(hello));
    }
    else {
        sendData(packetMaker()->makeDataAliveCheck());
        if (++_aliveCheckCount > _maxAliveCount) {
            B1LOG("alive check failed -> client force to disconnect: handle_id[%d], aliveCheckCount[%d], maxAliveCount[%d]", sessionHandleID(), _aliveCheckCount.load(), _maxAliveCount);
            disconnect();
        }
    }
    if (firstConnectedProcess && _messageListener) {
        _messageListener->onClientSessionConnected(sessionHandleID());
    }
    if (isHelloAccepted()) {
        sendEssentialMessages();
    }
    notifyRequestResults(_requestManager.removeTimedOutRequests(), E1BaseProtocol::REQUEST_RESULT_TIMEOUT);
}

void E1BaseClientSession::implProcessDisconnected()
{
    uint64 now = B1TickUtil::currentTick();
    if (B1TickUtil::diffTick(_lastReconnectTick, now) >= _nextReconnectInterval) {
        _lastReconnectTick = now;
        _nextReconnectInterval = generateNextReconnectInterval();
        reconnect();
    }
}

int64 E1BaseClientSession::generateNextReconnectInterval() const
{
    int64 min = E1BaseProtocol::CONSTS_CLIENT_RECONNECT_INTERVAL_MIN;
    int64 max = E1BaseProtocol::CONSTS_CLIENT_RECONNECT_INTERVAL_MAX;
    return (rand() % (max - min)) + min;
}

auto E1BaseClientSession::packetMaker() const -> E1BasePacketMaker*
{
    return owner()->packetMaker();
}

void E1BaseClientSession::resetAliveCheckCount()
{
    _aliveCheckCount = 0;
}

bool E1BaseClientSession::sendData(const std::vector<uint8>& data)
{
    return writeData(data);
}

void E1BaseClientSession::notifyRequestResults(const std::list<uint32>& requestNumbers, int32 result)
{
    for (uint32 requestNumber : requestNumbers) {
        B1LOG("request failed: handle_id[%d], request_number[%u], result[%d]", sessionHandleID(), requestNumber, result);
        if (_messageListener) {
            _messageListener->onClientSessionRequestResult(sessionHandleID(), requestNumber, result, B1String());
        }
    }
}

void E1BaseClientSession::sendEssentialMessages()
{
    B1AutoLock al(_essentialMessagesLock);
    sendEssentialMessagesWithoutLock();
}

void E1BaseClientSession::sendEssentialMessagesWithoutLock()
{
    while (_essentialMessages.empty() != true) {
        if (writeData(_essentialMessages.front()) != true) {
            B1LOG("send essential_messages failed -> keep remains: handle_id[%d], count[%u]", sessionHandleID(), static_cast<uint32>(_essentialMessages.size()));
            break;
        }
        _essentialMessages.pop_front();
    }
}

bool E1BaseClientSession::trySendData(const std::vector<uint8>& data, bool isEssential)
{
    B1AutoLock al(_essentialMessagesLock);
    if (isHelloAccepted()) {
        sendEssentialMessagesWithoutLock();
        if (_essentialMessages.empty() || isEssential != true) {
            if (writeData(data)) {
                return true;
            }
        }
    }
    if (isEssential) {
        if (_essentialMessages.size() >= CONSTS_MAX_ESSENTIAL_MESSAGE_COUNT) {
            B1LOG("essential_messages full -> drop the oldest: handle_id[%d], count[%u]", sessionHandleID(), static_cast<uint32>(_essentialMessages.size()));
            _essentialMessages.pop_front();
        }
        _essentialMessages.push_back(data);
    }
    return false;
}

uint32 E1BaseClientSession::sendTextMessageReq(const B1String& message, uint32 timeout)
{
    const uint32 requestNumber = _requestManager.addRequest(timeout);
    if (sendData(packetMaker()->makeDataTextMessageReq(requestNumber, message)) != true) {
        _requestManager.removeRequest(requestNumber);
        return E1BaseProtocol::REQUEST_NUMBER_NONE;
    }
    return requestNumber;
}

bool E1BaseClientSession::sendTextMessageRsp(uint32 requestNumber, const B1String& message)
{
    return sendData(packetMaker()->makeDataTextMessageRsp(requestNumber, message));
}

bool E1BaseClientSession::isHelloAccepted() const
{
    return E1BaseProtocol::HELLO_RESULT_ACCEPTED == _helloResult;
}
