//
// E1BaseClient.h
//
// Library: E1Network
// Package: E1Network
// Module:  E1Network
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1NETWORK_BASE_CLIENT_H
#define _E1NETWORK_BASE_CLIENT_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1Lock.h>
#include <B1Network/B1BaseClient.h>
#include <E1Network/E1BaseProtocol.h>

#include <set>

namespace Ella {
    class E1BasePacketMaker;
    //  same as D1BaseClient, except: no client id. a session sends Hello(SiteWorkerID, WorkerID, BuildNum, protocol name) right after connected,
    //  and application messages are sent only after the Hello is accepted.
    //  handleID of connect()/send*() is the B1 network handle of the connection, chosen by the service.
    //  the SiteWorkerID of the Worker on the other end is known from the accepted Hello: peerSiteWorkerID().
    class E1BaseClient : protected B1BaseClient {
    public:
        E1BaseClient(B1String&& protocolName, int32 maxAliveCount, int32 aliveInterval);
        virtual ~E1BaseClient();
    public:
        enum SEND_RESULT {
            SEND_RESULT_SUCCESS = 0,
            SEND_RESULT_NO_HANDLE_ID_FOUND,
            SEND_RESULT_NETWORK_ERROR,
            SEND_RESULT_HELLO_NOT_ACCEPTED,
            SEND_RESULT_QUEUED,     //  essential message: sent after the next Hello is accepted.
        };
    protected:
        const B1String _protocolName;
        const int32 _maxAliveCount;
        const int32 _aliveInterval;
        std::shared_ptr<E1BasePacketMaker> _packetMaker;
    private:
        mutable B1Lock _helloLock;
        int32 _helloSiteWorkerID;
        int32 _helloBuildNum;
        B1String _helloWorkerID;
    protected:
        virtual bool implInitialize() { return true; }
        virtual void implFinalize() {}
        virtual std::shared_ptr<E1BasePacketMaker> createPacketMaker();
        virtual B1BaseClientSession* createE1BaseClientSession(B1ClientSocket* clientSocket, void* param);
    protected:
        virtual std::shared_ptr<B1BaseSessionManager> createSessionManager() override;
        virtual B1BaseClientSession* createSession(B1ClientSocket* clientSocket, void* param) override;
    protected:
        int32 connectionStatus(int32 handleID) const;
    public:
        E1BasePacketMaker* packetMaker() const { return _packetMaker.get(); }
        void setHello(int32 siteWorkerID, B1String&& workerID, int32 buildNum);    //  used from the next connection. (SiteWorkerID changes when the Worker is registered)
        E1BaseProtocol::DataHelloReq helloReq() const;
        const B1String& protocolName() const { return _protocolName; }
        bool initialize();
        void finalize();
        bool connect(const B1String& address, uint16 port, int32 handleID, void* param = nullptr);
        bool isConnected(int32 handleID, int32* reason = nullptr) const;
        bool isHelloAccepted(int32 handleID) const;
        int32 peerSiteWorkerID(int32 handleID) const;   //  E1Consts::ID_INVALID if not connected or the Hello is not accepted.
        SEND_RESULT sendTextMessage(int32 handleID, const B1String& message, bool isEssential = false);
        SEND_RESULT sendTextMessageBunch(int32 handleID, int32 index, int32 indexCount, const B1String& message);
        void sendTextMessageToAllSessions(const B1String& message, std::set<int32>* sentHandleIDs = nullptr);   //  Hello accepted sessions only.
        SEND_RESULT sendBinary(int32 handleID, int32 index, int32 indexCount, const std::vector<uint8>& binaryData);
        uint32 sendTextMessageReq(int32 handleID, const B1String& message, uint32 timeout);    //  return request number, 0 if not sent.
        SEND_RESULT sendTextMessageRsp(int32 handleID, uint32 requestNumber, const B1String& message);
    };
}   //  !Ella

#endif  // !_E1NETWORK_BASE_CLIENT_H
