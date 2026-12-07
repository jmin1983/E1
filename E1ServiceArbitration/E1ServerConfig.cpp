//
// E1ServerConfig.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1ServerConfig.h"
#include "E1ServerConfigMsg.h"

#include <B1Base/B1Archive.h>
#include <B1Base/B1Archive.hpp>

using namespace Ella;

E1ServerConfig::E1ServerConfig()
    : B1Object()
    , E1NotifiableObject()
    , E1RedisHashmapObject()
    , _floatingIP("FloatingIP", "")
    , _redundant("Redundant", false)
    , _servers("Servers", std::vector<E1RegisteredWorker>())
{
}

E1ServerConfig::~E1ServerConfig()
{
}

void E1ServerConfig::archiveTo(B1Archive* archive) const
{
    writeDataToArchive(_floatingIP, archive);
    writeDataToArchive(_redundant, archive);
    writeObjectArrayToArchive(_servers, archive);
}

void E1ServerConfig::unarchiveFrom(const B1Archive& archive)
{
    readDataFromArchive(archive, &_floatingIP);
    readDataFromArchive(archive, &_redundant);
    readObjectArrayFromArchive(archive, &_servers);
}

B1String E1ServerConfig::redisKey() const
{
    return "System:ServerConfig";
}

auto E1ServerConfig::createMessageObject() const -> std::shared_ptr<E1MessageObject>
{
    return std::make_shared<E1ServerConfigMsg>(this);
}

int32 E1ServerConfig::checkHello(const E1BaseProtocol::DataHelloReq& hello, const B1String& peerAddress, int32* siteWorkerID, B1String* reason) const
{
    //  only two servers on a wired network, set at installation: the real IP is enough.
    for (const auto& server : servers()) {
        if (server.ip() == peerAddress) {
            *siteWorkerID = hello._siteWorkerID;
            return E1BaseProtocol::HELLO_RESULT_ACCEPTED;
        }
    }
    reason->format("ip[%s] not in the server config", peerAddress.cString());
    return E1BaseProtocol::HELLO_RESULT_REGISTRATION_MISMATCH;
}
