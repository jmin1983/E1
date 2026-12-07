//
// E1RegistrationList.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1RegistrationList.h"
#include "E1RegistrationListMsg.h"

#include <B1Base/B1Archive.h>
#include <B1Base/B1Archive.hpp>

#include <E1Base/E1ProductIdentifier.h>

using namespace Ella;

E1RegistrationList::E1RegistrationList()
    : B1Object()
    , E1NotifiableObject()
    , E1RedisHashmapObject()
    , _version("Version", 0)
    , _site("Site", E1ProductIdentifier::SITE_UNKNOWN)
    , _timeZone("TimeZone", "")
    , _workers("Workers", std::vector<E1RegisteredWorker>())
{
}

E1RegistrationList::~E1RegistrationList()
{
}

void E1RegistrationList::archiveTo(B1Archive* archive) const
{
    writeDataToArchive(_version, archive);
    writeDataToArchive(_site, archive);
    writeDataToArchive(_timeZone, archive);
    writeObjectArrayToArchive(_workers, archive);
}

void E1RegistrationList::unarchiveFrom(const B1Archive& archive)
{
    readDataFromArchive(archive, &_version);
    readDataFromArchive(archive, &_site);
    readDataFromArchive(archive, &_timeZone);
    readObjectArrayFromArchive(archive, &_workers);
}

B1String E1RegistrationList::redisKey() const
{
    return "SiteInfo:RegistrationList";
}

auto E1RegistrationList::createMessageObject() const -> std::shared_ptr<E1MessageObject>
{
    return std::make_shared<E1RegistrationListMsg>(this);
}

int32 E1RegistrationList::checkHello(const E1BaseProtocol::DataHelloReq& hello, const B1String& peerAddress, int32* siteWorkerID, B1String* reason) const
{
    for (const auto& worker : workers()) {
        //  without SiteWorkerID(AS lost), the Worker is found by its WorkerID.
        const bool isTarget = hello._siteWorkerID >= 0 ? worker.siteWorkerID() == hello._siteWorkerID : worker.workerID() == hello._workerID;
        if (isTarget != true) {
            continue;
        }
        if (worker.workerID() != hello._workerID || worker.ip() != peerAddress) {
            reason->format("registered: site_worker_id[%d], worker_id[%s], ip[%s]", worker.siteWorkerID(), worker.workerID().cString(), worker.ip().cString());
            return E1BaseProtocol::HELLO_RESULT_REGISTRATION_MISMATCH;
        }
        *siteWorkerID = worker.siteWorkerID();
        return E1BaseProtocol::HELLO_RESULT_ACCEPTED;
    }
    if (hello._siteWorkerID >= 0) {
        reason->format("site_worker_id[%d] not in the registration list", hello._siteWorkerID);
        return E1BaseProtocol::HELLO_RESULT_REGISTRATION_MISMATCH;
    }
    reason->from("unknown worker_id");
    return E1BaseProtocol::HELLO_RESULT_NOT_REGISTERED;
}
