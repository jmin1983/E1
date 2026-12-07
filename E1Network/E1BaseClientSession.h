//
// E1BaseClientSession.h
//
// Library: E1Network
// Package: E1Network
// Module:  E1Network
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1NETWORK_BASE_CLIENT_SESSION_H
#define _E1NETWORK_BASE_CLIENT_SESSION_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1Lock.h>
#include <B1Network/B1ArrayBufferClientSession.h>
#include <E1Network/E1BasePacketAnalyzer.h>
#include <E1Network/E1BaseRequestManager.h>

#include <atomic>
#include <list>
#include <vector>

namespace Ella {
    class E1BaseClient;
    class E1BaseClientSessionMessageListener;
    class E1BasePacketMaker;
    //  same as D1BaseClientSession, except: sends Hello request instead of NOTIFY_ID, and keeps the Hello result.
    class E1BaseClientSession : protected E1BasePacketAnalyzer
                              , public B1ArrayBufferClientSession {
    public:
        E1BaseClientSession(B1ClientSocket* clientSocket, B1BaseClientSessionListener* listener, E1BaseClient* owner, int32 maxAliveCount,
                            E1BaseClientSessionMessageListener* messageListener = nullptr, size_t defaultBufferSize = CONSTS_DEFAULT_BUFFER_RESERVED_SIZE);
        virtual ~E1BaseClientSession();
    private:
        enum CONSTS {
            CONSTS_MAX_ESSENTIAL_MESSAGE_COUNT = 1000,
        };
        const int32 _maxAliveCount;
        std::atomic<int32> _aliveCheckCount;
        uint64 _lastReconnectTick;
        uint64 _nextReconnectInterval;
        std::atomic<int32> _helloResult;     //  E1BaseProtocol::HELLO_RESULT.
        std::atomic<int32> _peerSiteWorkerID;   //  from the accepted Hello. E1Consts::ID_INVALID if not accepted.
        E1BaseRequestManager _requestManager;
        B1Lock _essentialMessagesLock;
        std::list<std::vector<uint8> > _essentialMessages;
    protected:
        E1BaseClient* _owner;
        E1BaseClientSessionMessageListener* _messageListener;
    protected:  //  E1BasePacketAnalyzer
        void implOnProtocolTypeAliveCheck() final;
        virtual void implOnProtocolTypeHelloRsp(E1BaseProtocol::DataHelloRsp&& hello) override;
        virtual void implOnProtocolTypeTextMessage(B1String&& message) override;
        virtual void implOnProtocolTypeTextMessageBunch(int32 index, int32 indexCount, B1String&& message) override;
        virtual void implOnProtocolTypeBinary(int32 index, int32 indexCount, std::vector<uint8>&& binaryData) override;
        virtual void implOnProtocolTypeTextMessageReq(uint32 requestNumber, B1String&& message) override;
        virtual void implOnProtocolTypeTextMessageRsp(uint32 requestNumber, B1String&& message) override;
    protected:  //  B1BaseClientSession
        void onReadComplete(uint8* data, size_t dataSize) final;
        virtual void implOnConnect() override;
        virtual void implOnDisconnected(int32 reason) override;
        virtual void implProcessConnected(bool firstConnectedProcess) override;
        virtual void implProcessDisconnected() override;
    protected:
        int64 generateNextReconnectInterval() const;
    protected:
        E1BaseClient* owner() const { return _owner; }
        E1BasePacketMaker* packetMaker() const;
        void resetAliveCheckCount();
        void notifyRequestResults(const std::list<uint32>& requestNumbers, int32 result);
        void sendEssentialMessages();
        void sendEssentialMessagesWithoutLock();    //  _essentialMessagesLock must be locked by caller.
    public:
        bool sendData(const std::vector<uint8>& data);
        bool trySendData(const std::vector<uint8>& data, bool isEssential);  //  essential data is queued if not sent.
        uint32 sendTextMessageReq(const B1String& message, uint32 timeout);    //  return 0 if not sent. the result may be notified before this returns.
        bool sendTextMessageRsp(uint32 requestNumber, const B1String& message);
        int32 helloResult() const { return _helloResult; }
        bool isHelloAccepted() const;
        int32 peerSiteWorkerID() const { return _peerSiteWorkerID; }
    };
}   //  !Ella

#endif  // !_E1NETWORK_BASE_CLIENT_SESSION_H
