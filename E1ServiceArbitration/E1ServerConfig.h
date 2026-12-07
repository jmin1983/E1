//
// E1ServerConfig.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_SERVER_CONFIG_H
#define _E1SERVICEARBITRATION_SERVER_CONFIG_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1DataType.h>

#include <E1Base/E1RedisHashmapObject.h>
#include <E1Message/E1NotifiableObject.h>
#include <E1Network/E1BaseProtocol.h>
#include <E1ServiceArbitration/E1RegisteredWorker.h>

#include <vector>

namespace Ella {
    //  set when the servers are installed. a server writes its own SiteWorkerID and WorkerID at its first start, replicated by W8.
    class E1ServerConfig : public E1NotifiableObject
                         , public E1RedisHashmapObject {
    public:
        E1ServerConfig();
        virtual ~E1ServerConfig();
    protected:
        DataString _floatingIP;
        DataBool _redundant;
        std::pair<const B1String, std::vector<E1RegisteredWorker> > _servers;    //  SiteWorkerID, WorkerID and the real IP of each server.
    protected:
        void archiveTo(B1Archive* archive) const final;
        void unarchiveFrom(const B1Archive& archive) final;
        B1String redisKey() const final;
        std::shared_ptr<E1MessageObject> createMessageObject() const final;
    public:
        const B1String& floatingIP() const { return _floatingIP.second; }
        bool isRedundant() const { return _redundant.second; }
        const std::vector<E1RegisteredWorker>& servers() const { return _servers.second; }

        void setFloatingIP(B1String&& value) { _floatingIP.second = std::move(value); }
        void setRedundant(bool value) { _redundant.second = value; }
        void addServer(E1RegisteredWorker&& server) { _servers.second.push_back(std::move(server)); }
        void clearServers() { _servers.second.clear(); }
        int32 checkHello(const E1BaseProtocol::DataHelloReq& hello, const B1String& peerAddress, int32* siteWorkerID, B1String* reason) const;   //  return E1BaseProtocol::HELLO_RESULT.
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_SERVER_CONFIG_H
