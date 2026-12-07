//
// E1RegisteredWorker.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1RegisteredWorker.h"

#include <B1Base/B1Archive.h>

#include <E1Base/E1Consts.h>
#include <E1Base/E1ProductIdentifier.h>

using namespace Ella;

E1RegisteredWorker::E1RegisteredWorker()
    : B1Object()
    , _siteWorkerID("SiteWorkerID", E1Consts::ID_INVALID)
    , _workerID("WorkerID", "")
    , _ip("IP", "")
    , _type("Type", E1ProductIdentifier::TYPE_UNKNOWN)
    , _controllerType("ControllerType", E1ProductIdentifier::CONTROLLER_TYPE_UNKNOWN)
    , _withdrawn("Withdrawn", false)
{
}

E1RegisteredWorker::E1RegisteredWorker(E1RegisteredWorker&& r) noexcept
    : B1Object()
    , _siteWorkerID("SiteWorkerID", r._siteWorkerID.second)
    , _workerID("WorkerID", std::move(r._workerID.second))
    , _ip("IP", std::move(r._ip.second))
    , _type("Type", r._type.second)
    , _controllerType("ControllerType", r._controllerType.second)
    , _withdrawn("Withdrawn", r._withdrawn.second)
{
}

E1RegisteredWorker::~E1RegisteredWorker()
{
}

void E1RegisteredWorker::archiveTo(B1Archive* archive) const
{
    writeDataToArchive(_siteWorkerID, archive);
    writeDataToArchive(_workerID, archive);
    writeDataToArchive(_ip, archive);
    writeDataToArchive(_type, archive);
    writeDataToArchive(_controllerType, archive);
    writeDataToArchive(_withdrawn, archive);
}

void E1RegisteredWorker::unarchiveFrom(const B1Archive& archive)
{
    readDataFromArchive(archive, &_siteWorkerID);
    readDataFromArchive(archive, &_workerID);
    readDataFromArchive(archive, &_ip);
    readDataFromArchive(archive, &_type);
    readDataFromArchive(archive, &_controllerType);
    readDataFromArchive(archive, &_withdrawn);
}
