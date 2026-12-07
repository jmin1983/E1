//
// E1BaseServerSession.h
//
// Library: E1Network
// Package: E1Network
// Module:  E1Network
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1NETWORK_BASE_SERVER_SESSION_H
#define _E1NETWORK_BASE_SERVER_SESSION_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1Lock.h>
#include <B1Network/B1ArrayBufferServerSession.h>
#include <E1Network/E1BasePacketAnalyzer.h>
#include <E1Network/E1BaseRequestManager.h>

#include <atomic>
#include <list>

namespace Ella {
    class E1BasePacketMaker;
    class E1BaseServer;
    class E1BaseServerSessionMessageListener;
    //  same as D1BaseServerSession, except: the session is identified by the SiteWorkerID given by the accepted Hello (instead of NOTIFY_ID).
    //  not accepted: the connection is kept with alive check, application messages are ignored, and the Hello is checked again on recheckHello() of the server.
    class E1BaseServerSession : protected E1BasePacketAnalyzer
                              , public B1ArrayBufferServerSession {
    public:
        E1BaseServerSession(B1ServerSocket* serverSocket, B1BaseServerSessionListener* listener, E1BaseServer* owner, int32 maxAliveCount,
                            E1BaseServerSessionMessageListener* messageListener = nullptr, size_t defaultBufferSize = CONSTS_DEFAULT_BUFFER_RESERVED_SIZE);
        virtual ~E1BaseServerSession();
    private:
        const int32 _maxAliveCount;
        std::atomic<int32> _aliveCheckCount;
        mutable B1Lock _helloLock;
        bool _helloReceived;
        E1BaseProtocol::DataHelloReq _hello;
        int32 _helloResult;         //  E1BaseProtocol::HELLO_RESULT, last sent.
        int32 _helloCheckedCount;   //  E1BaseServer::helloCheckCount() when checked.
        E1BaseRequestManager _requestManager;
    protected:
        E1BaseServer* _owner;
        std::atomic<int32> _siteWorkerID;   //  SiteWorkerID of the Worker on the other end. E1Consts::ID_INVALID until the Hello is accepted.
        E1BaseServerSessionMessageListener* _messageListener;
    private:
        void checkHello();
        void notifyRequestResults(const std::list<uint32>& requestNumbers, int32 result);
    protected:  //  E1BasePacketAnalyzer
        void implOnProtocolTypeAliveCheck() final;
        virtual void implOnProtocolTypeHelloReq(E1BaseProtocol::DataHelloReq&& hello) override;
        virtual void implOnProtocolTypeTextMessage(B1String&& message) override;
        virtual void implOnProtocolTypeTextMessageBunch(int32 index, int32 indexCount, B1String&& message) override;
        virtual void implOnProtocolTypeBinary(int32 index, int32 indexCount, std::vector<uint8>&& binaryData) override;
        virtual void implOnProtocolTypeTextMessageReq(uint32 requestNumber, B1String&& message) override;
        virtual void implOnProtocolTypeTextMessageRsp(uint32 requestNumber, B1String&& message) override;
    protected:  //  B1BaseServerSession
        void onReadComplete(uint8* data, size_t dataSize) final;
        virtual void implOnServerSessionDisconnected(int32 reason) override;
        virtual void implProcessConnected(bool firstConnectedProcess) override;
    protected:
        E1BaseServer* owner() const { return _owner; }
        E1BasePacketMaker* packetMaker() const;
        void resetAliveCheckCount();
    public:
        bool sendData(const std::vector<uint8>& data);
        uint32 sendTextMessageReq(const B1String& message, uint32 timeout);    //  return 0 if not sent. the result may be notified before this returns.
        bool sendTextMessageRsp(uint32 requestNumber, const B1String& message);
        bool isHelloAccepted() const;
        int32 siteWorkerID() const { return _siteWorkerID; }
    };
}   //  !Ella

#endif  // !_E1NETWORK_BASE_SERVER_SESSION_H
