//
// E1BaseServerSession.cpp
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
#include "E1BaseServer.h"
#include "E1BaseServerHandleManager.h"
#include "E1BaseServerSession.h"
#include "E1BaseServerSessionMessageListener.h"

#include <E1Base/E1Consts.h>

using namespace Ella;

E1BaseServerSession::E1BaseServerSession(B1ServerSocket* serverSocket, B1BaseServerSessionListener* listener, E1BaseServer* owner, int32 maxAliveCount,
                                         E1BaseServerSessionMessageListener* messageListener, size_t defaultBufferSize)
    : E1BasePacketAnalyzer(defaultBufferSize)
    , B1ArrayBufferServerSession(serverSocket, listener)
    , _maxAliveCount(maxAliveCount)
    , _aliveCheckCount(0)
    , _helloLock()
    , _helloReceived(false)
    , _hello()
    , _helloResult(E1BaseProtocol::HELLO_RESULT_NOT_CHECKED)
    , _helloCheckedCount(0)
    , _owner(owner)
    , _id(E1Consts::ID_INVALID)
    , _messageListener(messageListener)
{
}

E1BaseServerSession::~E1BaseServerSession()
{
}

void E1BaseServerSession::checkHello()
{
    E1BaseProtocol::DataHelloReq hello;
    int32 result = E1BaseProtocol::HELLO_RESULT_NOT_CHECKED;
    B1String reason;
    {
        B1AutoLock al(_helloLock);
        if (_helloReceived != true || isValidID()) {
            return;
        }
        _helloCheckedCount = owner()->helloCheckCount();
        int32 siteWorkerID = E1Consts::ID_INVALID;
        result = owner()->checkHello(_hello, peerAddress(), &siteWorkerID, &reason);
        if (E1BaseProtocol::HELLO_RESULT_ACCEPTED == result) {
            if (owner()->handleManager()->addID(siteWorkerID, sessionHandleID()) != true) {
                result = E1BaseProtocol::HELLO_RESULT_SITE_WORKER_ID_IN_USE;
                reason.format("site_worker_id[%d] is in use by another session", siteWorkerID);
            }
            else {
                _id = siteWorkerID;
            }
        }
        if (result == _helloResult) {
            return; //  not changed: nothing to send.
        }
        _helloResult = result;
        hello._siteWorkerID = _hello._siteWorkerID;
        hello._buildNum = _hello._buildNum;
        hello._workerID = _hello._workerID.copy();
        hello._protocolName = _hello._protocolName.copy();
    }
    B1LOG("hello checked: id[%d], result[%d], reason[%s], site_worker_id[%d], worker_id[%s], protocol[%s], build_num[%d], address[%s]",
          _id.load(), result, reason.cString(), hello._siteWorkerID, hello._workerID.cString(), hello._protocolName.cString(), hello._buildNum, peerAddress().cString());
    writeData(packetMaker()->makeDataHelloRsp(result, reason));
    owner()->onHelloChecked(hello, peerAddress(), result, reason);
}

void E1BaseServerSession::implOnProtocolTypeAliveCheck()
{
    resetAliveCheckCount();
    writeData(packetMaker()->makeDataAliveCheck());
}

void E1BaseServerSession::implOnProtocolTypeHelloReq(E1BaseProtocol::DataHelloReq&& hello)
{
    resetAliveCheckCount();
    {
        B1AutoLock al(_helloLock);
        if (_helloReceived) {
            B1LOG("hello already received -> disconnect: id[%d], address[%s]", _id.load(), peerAddress().cString());
            disconnect();
            return;
        }
        _helloReceived = true;
        _hello = std::move(hello);
    }
    checkHello();
}

void E1BaseServerSession::notifyRequestResults(const std::list<uint32>& requestNumbers, int32 result)
{
    for (uint32 requestNumber : requestNumbers) {
        B1LOG("request failed: id[%d], request_number[%u], result[%d]", _id.load(), requestNumber, result);
        if (_messageListener) {
            _messageListener->onServerSessionRequestResult(requestNumber, result, B1String());
        }
    }
}

void E1BaseServerSession::implOnProtocolTypeTextMessage(B1String&& message)
{
    resetAliveCheckCount();
    if (isValidID() != true) {
        B1LOG("hello not accepted -> message ignored: address[%s]", peerAddress().cString());
        return;
    }
    if (_messageListener) {
        _messageListener->onRecvServerDataTextMessage(std::move(message));
    }
}

void E1BaseServerSession::implOnProtocolTypeTextMessageBunch(int32 index, int32 indexCount, B1String&& message)
{
    resetAliveCheckCount();
    if (isValidID() != true) {
        B1LOG("hello not accepted -> message bunch ignored: address[%s]", peerAddress().cString());
        return;
    }
    if (_messageListener) {
        _messageListener->onRecvServerDataTextMessageBunch(index, indexCount, std::move(message));
    }
}

void E1BaseServerSession::implOnProtocolTypeBinary(int32 index, int32 indexCount, std::vector<uint8>&& binaryData)
{
    resetAliveCheckCount();
    if (isValidID() != true) {
        B1LOG("hello not accepted -> binary ignored: address[%s]", peerAddress().cString());
        return;
    }
    if (_messageListener) {
        _messageListener->onRecvServerDataBinary(index, indexCount, std::move(binaryData));
    }
}

void E1BaseServerSession::implOnProtocolTypeTextMessageReq(uint32 requestNumber, B1String&& message)
{
    resetAliveCheckCount();
    if (isValidID() != true) {
        B1LOG("hello not accepted -> request ignored: address[%s]", peerAddress().cString());
        return;
    }
    if (_messageListener) {
        _messageListener->onRecvServerDataTextMessageReq(requestNumber, std::move(message));
    }
}

void E1BaseServerSession::implOnProtocolTypeTextMessageRsp(uint32 requestNumber, B1String&& message)
{
    resetAliveCheckCount();
    if (_requestManager.removeRequest(requestNumber) != true) {
        B1LOG("response of no waiting request ignored: id[%d], request_number[%u]", _id.load(), requestNumber);
        return;
    }
    if (_messageListener) {
        _messageListener->onServerSessionRequestResult(requestNumber, E1BaseProtocol::REQUEST_RESULT_SUCCESS, std::move(message));
    }
}

void E1BaseServerSession::onReadComplete(uint8* data, size_t dataSize)
{
    if (analyzeData(data, dataSize) != true) {
        disconnect();
    }
}

void E1BaseServerSession::implOnServerSessionDisconnected(int32 reason)
{
    notifyRequestResults(_requestManager.removeAllRequests(), E1BaseProtocol::REQUEST_RESULT_DISCONNECTED);
    int32 removedID = E1Consts::ID_INVALID;
    {
        B1AutoLock al(_helloLock);  //  same lock as checkHello(): no Hello is accepted after this.
        _helloReceived = false;
        if (isValidID()) {
            removedID = _id;
            owner()->handleManager()->removeID(_id);
            _id = E1Consts::ID_INVALID;
        }
    }
    if (removedID != E1Consts::ID_INVALID) {
        B1LOG("remove handle: id[%d]", removedID);
        owner()->recheckHello();    //  a session waiting for this SiteWorkerID(SITE_WORKER_ID_IN_USE) can be accepted now.
    }
    else {
        B1LOG("not accepted handle disconnected: address[%s]", peerAddress().cString());
    }
}

void E1BaseServerSession::implProcessConnected(bool firstConnectedProcess)
{
    bool helloReceived = false;
    bool recheckNeeded = false;
    {
        B1AutoLock al(_helloLock);
        helloReceived = _helloReceived;
        recheckNeeded = helloReceived && isValidID() != true && _helloCheckedCount != owner()->helloCheckCount();
    }
    if (helloReceived != true) {
        if (++_aliveCheckCount > _maxAliveCount * E1BaseProtocol::CONSTS_HELLO_TIMEOUT_ALIVE_COUNT_TIMES) {
            B1LOG("hello timedout -> server force to disconnect: aliveInterval[%d], aliveCheckCount[%d], maxAliveCount[%d], address[%s]",
                  owner()->aliveInterval(), _aliveCheckCount.load(), _maxAliveCount * E1BaseProtocol::CONSTS_HELLO_TIMEOUT_ALIVE_COUNT_TIMES, peerAddress().cString());
            disconnect();
        }
        return;
    }
    if (recheckNeeded) {
        checkHello();
    }
    if (++_aliveCheckCount > _maxAliveCount) {
        B1LOG("alive check failed -> server force to disconnect: id[%d], aliveInterval[%d], aliveCheckCount[%d], maxAliveCount[%d]",
              _id.load(), owner()->aliveInterval(), _aliveCheckCount.load(), _maxAliveCount);
        disconnect();
    }
    notifyRequestResults(_requestManager.removeTimedOutRequests(), E1BaseProtocol::REQUEST_RESULT_TIMEOUT);
}

auto E1BaseServerSession::packetMaker() const -> E1BasePacketMaker*
{
    return owner()->packetMaker();
}

void E1BaseServerSession::resetAliveCheckCount()
{
    _aliveCheckCount = 0;
}

bool E1BaseServerSession::sendData(const std::vector<uint8>& data)
{
    if (isValidID() != true) {
        B1LOG("hello not accepted. ignore sendData: address[%s]", peerAddress().cString());
        return false;
    }
    return writeData(data);
}

uint32 E1BaseServerSession::sendTextMessageReq(const B1String& message, uint32 timeout)
{
    const uint32 requestNumber = _requestManager.addRequest(timeout);
    if (sendData(packetMaker()->makeDataTextMessageReq(requestNumber, message)) != true) {
        _requestManager.removeRequest(requestNumber);
        return 0;
    }
    return requestNumber;
}

bool E1BaseServerSession::sendTextMessageRsp(uint32 requestNumber, const B1String& message)
{
    return sendData(packetMaker()->makeDataTextMessageRsp(requestNumber, message));
}

bool E1BaseServerSession::isValidID() const
{
    return id() != E1Consts::ID_INVALID;
}
