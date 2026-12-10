//
// E1BaseServer.h
//
// Library: E1Network
// Package: E1Network
// Module:  E1Network
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1NETWORK_BASE_SERVER_H
#define _E1NETWORK_BASE_SERVER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1Lock.h>
#include <B1Network/B1BaseServer.h>
#include <E1Network/E1BaseProtocol.h>

#include <atomic>
#include <set>

namespace Ella {
    class E1BaseServerHandleManager;
    class E1BasePacketMaker;
    //  same as D1BaseServer, except: a session is identified by SiteWorkerID after its Hello is accepted (instead of NOTIFY_ID).
    //  a session whose Hello is not accepted stays connected, but its application messages are not processed and nothing is sent to it.
    //  call recheckHello() when the registration list is updated: not accepted sessions check their Hello again.
    class E1BaseServer : protected B1BaseServer {
    public:
        E1BaseServer(B1String&& protocolName, int32 maxAliveCount, int32 aliveInterval);  //  alive check every aliveInterval. timed out if exceeds maxAliveCount.
        virtual ~E1BaseServer();
    public:
        enum SEND_RESULT {
            SEND_RESULT_SUCCESS = 0,
            SEND_RESULT_NO_SITE_WORKER_ID_FOUND,
            SEND_RESULT_NETWORK_ERROR,
        };
    protected:
        const B1String _protocolName;
        const int32 _maxAliveCount;
        const int32 _aliveInterval;
        std::shared_ptr<E1BaseServerHandleManager> _handleManager;
        std::shared_ptr<E1BasePacketMaker> _packetMaker;
    private:
        mutable B1Lock _helloCheckCountLock;
        int32 _helloCheckCount;
        std::atomic<int32> _helloSiteWorkerID;
    protected:
        virtual bool implInitialize() { return true; }
        virtual void implFinalize() {}
        virtual std::shared_ptr<E1BasePacketMaker> createPacketMaker();
        //  called after the protocol name is checked. return E1BaseProtocol::HELLO_RESULT, set siteWorkerID(of the Worker on the other end) if accepted.
        //  default: accepts any registered SiteWorkerID. a service checks the registration list (SiteWorkerID, WorkerID, IP) here.
        virtual int32 implCheckHello(const E1BaseProtocol::DataHelloReq& hello, const B1String& peerAddress, int32* siteWorkerID, B1String* reason);
        virtual void implOnHelloChecked(const E1BaseProtocol::DataHelloReq& hello, const B1String& peerAddress, int32 result, const B1String& reason, int32 siteWorkerID) {}   //  called when the result of a session changes. (ex. alarm on mismatch)
        virtual void implOnSessionDisconnected(int32 siteWorkerID) {}  //  called when an accepted session is disconnected.
    protected:
        virtual std::shared_ptr<B1BaseSessionManager> createSessionManager() override;
        virtual B1BaseServerSession* createSession(B1ServerSocket* serverSocket) override;
    public:
        E1BaseServerHandleManager* handleManager() const { return _handleManager.get(); }
        E1BasePacketMaker* packetMaker() const { return _packetMaker.get(); }
        const B1String& protocolName() const { return _protocolName; }
        int32 checkHello(const E1BaseProtocol::DataHelloReq& hello, const B1String& peerAddress, int32* siteWorkerID, B1String* reason);
        void onHelloChecked(const E1BaseProtocol::DataHelloReq& hello, const B1String& peerAddress, int32 result, const B1String& reason, int32 siteWorkerID);
        void onSessionDisconnected(int32 siteWorkerID);
        void recheckHello();
        int32 helloCheckCount() const;
        void setHello(int32 siteWorkerID);  //  SiteWorkerID of this Worker, sent in the Hello responses from now on.
        int32 helloSiteWorkerID() const { return _helloSiteWorkerID; }
        bool initialize(int32 port);
        void finalize();
        //  siteWorkerID: SiteWorkerID of the Worker on the other end of the session.
        SEND_RESULT sendTextMessage(int32 siteWorkerID, const B1String& message);
        SEND_RESULT sendTextMessageBunch(int32 siteWorkerID, int32 index, int32 indexCount, const B1String& message);
        int32 aliveInterval() const { return _aliveInterval; }
        bool containsSiteWorkerID(int32 siteWorkerID) const;
        void sendTextMessageToAllSessions(const B1String& message, std::set<int32>* sentSiteWorkerIDs = nullptr);   //  Hello accepted sessions only.
        SEND_RESULT sendBinary(int32 siteWorkerID, int32 index, int32 indexCount, const std::vector<uint8>& binaryData);
        uint32 sendTextMessageReq(int32 siteWorkerID, const B1String& message, uint32 timeout);    //  return request number, 0 if not sent.
        SEND_RESULT sendTextMessageRsp(int32 siteWorkerID, uint32 requestNumber, const B1String& message);
    };
}   //  !Ella

#endif  // !_E1NETWORK_BASE_SERVER_H
