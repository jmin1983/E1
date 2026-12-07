//
// E1RegistrationList.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_REGISTRATION_LIST_H
#define _E1SERVICEARBITRATION_REGISTRATION_LIST_H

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
    class E1RegistrationList : public E1NotifiableObject
                             , public E1RedisHashmapObject {
    public:
        E1RegistrationList();
        virtual ~E1RegistrationList();
    protected:
        DataInt32 _version;
        DataInt32 _site;
        DataString _timeZone;
        std::pair<const B1String, std::vector<E1RegisteredWorker> > _workers;
    protected:
        void archiveTo(B1Archive* archive) const final;
        void unarchiveFrom(const B1Archive& archive) final;
        B1String redisKey() const final;
        std::shared_ptr<E1MessageObject> createMessageObject() const final;
    public:
        int32 version() const { return _version.second; }
        int32 site() const { return _site.second; }
        const B1String& timeZone() const { return _timeZone.second; }
        const std::vector<E1RegisteredWorker>& workers() const { return _workers.second; }

        void setVersion(int32 value) { _version.second = value; }
        void setSite(int32 value) { _site.second = value; }
        void setTimeZone(B1String&& value) { _timeZone.second = std::move(value); }
        void addWorker(E1RegisteredWorker&& worker) { _workers.second.push_back(std::move(worker)); }
        void clearWorkers() { _workers.second.clear(); }
        int32 checkHello(const E1BaseProtocol::DataHelloReq& hello, const B1String& peerAddress, int32* siteWorkerID, B1String* reason) const;   //  return E1BaseProtocol::HELLO_RESULT.
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_REGISTRATION_LIST_H
