//
// E1RegisteredWorkerServer.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1RegisteredWorkerServer.h"
#include "E1RegistrationList.h"

using namespace Ella;

E1RegisteredWorkerServer::E1RegisteredWorkerServer(B1String&& protocolName, int32 maxAliveCount, int32 aliveInterval)
    : E1BaseServer(std::move(protocolName), maxAliveCount, aliveInterval)
    , _registrationListLock()
    , _registrationList()
{
}

E1RegisteredWorkerServer::~E1RegisteredWorkerServer()
{
}

int32 E1RegisteredWorkerServer::implCheckHello(const E1BaseProtocol::DataHelloReq& hello, const B1String& peerAddress, int32* siteWorkerID, B1String* reason)
{
    std::shared_ptr<const E1RegistrationList> list;
    {
        B1AutoLock al(_registrationListLock);
        list = _registrationList;
    }
    if (list == nullptr) {
        reason->from("no registration list");
        return E1BaseProtocol::HELLO_RESULT_NOT_REGISTERED;
    }
    return list->checkHello(hello, peerAddress, siteWorkerID, reason);
}

void E1RegisteredWorkerServer::setRegistrationList(std::shared_ptr<const E1RegistrationList> list)
{
    {
        B1AutoLock al(_registrationListLock);
        _registrationList = list;
    }
    recheckHello();
}
