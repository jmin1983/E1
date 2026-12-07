//
// E1RegisteredWorkerServer.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_REGISTERED_WORKER_SERVER_H
#define _E1SERVICEARBITRATION_REGISTERED_WORKER_SERVER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1Lock.h>

#include <E1Network/E1BaseServer.h>

#include <memory>

namespace Ella {
    class E1RegistrationList;
    //  accepts only the Workers on the registration list (E1RegistrationList::checkHello). none is accepted before setRegistrationList().
    class E1RegisteredWorkerServer : public E1BaseServer {
    public:
        E1RegisteredWorkerServer(B1String&& protocolName, int32 maxAliveCount, int32 aliveInterval);
        virtual ~E1RegisteredWorkerServer();
    private:
        mutable B1Lock _registrationListLock;
        std::shared_ptr<const E1RegistrationList> _registrationList;
    protected:
        int32 implCheckHello(const E1BaseProtocol::DataHelloReq& hello, const B1String& peerAddress, int32* siteWorkerID, B1String* reason) final;
    public:
        void setRegistrationList(std::shared_ptr<const E1RegistrationList> list);   //  the Hello of not accepted sessions is checked again.
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_REGISTERED_WORKER_SERVER_H
