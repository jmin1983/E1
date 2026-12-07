//
// E1FASStandbyServer.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_FAS_STANDBY_SERVER_H
#define _E1SERVICEARBITRATION_FAS_STANDBY_SERVER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1Lock.h>

#include <E1Network/E1BaseServer.h>

#include <memory>

namespace Ella {
    class E1BaseServerSessionMessageListener;
    class E1FASMsgEpochReplicaRsp;
    class E1ServerConfig;
    //  W8: Active FAS -> Stand-by FAS. accepts only the other server of the server config. none is accepted before setServerConfig().
    class E1FASStandbyServer : public E1BaseServer {
    public:
        E1FASStandbyServer(int32 maxAliveCount, int32 aliveInterval, E1BaseServerSessionMessageListener* listener);
        virtual ~E1FASStandbyServer();
    protected:
        E1BaseServerSessionMessageListener* _listener;
    private:
        mutable B1Lock _serverConfigLock;
        std::shared_ptr<const E1ServerConfig> _serverConfig;
    protected:
        int32 implCheckHello(const E1BaseProtocol::DataHelloReq& hello, const B1String& peerAddress, int32* siteWorkerID, B1String* reason) final;
        virtual B1BaseServerSession* createSession(B1ServerSocket* serverSocket) override;
    public:
        void setServerConfig(std::shared_ptr<const E1ServerConfig> config);   //  the Hello of not accepted sessions is checked again.
        SEND_RESULT sendEpochReplicaRsp(int32 siteWorkerID, uint32 requestNumber, const E1FASMsgEpochReplicaRsp& rsp);
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_FAS_STANDBY_SERVER_H
