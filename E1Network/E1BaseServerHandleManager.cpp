//
// E1BaseServerHandleManager.cpp
//
// Library: E1Network
// Package: E1Network
// Module:  E1Network
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Network.h"
#include "E1BaseServerHandleManager.h"

#include <E1Base/E1Consts.h>

using namespace Ella;

E1BaseServerHandleManager::E1BaseServerHandleManager()
{
}

E1BaseServerHandleManager::~E1BaseServerHandleManager()
{
}

bool E1BaseServerHandleManager::containsSiteWorkerID(int32 siteWorkerID) const
{
    B1AutoLock al(_siteWorkerIDHandleMapLock);
    return _siteWorkerIDHandleMap.find(siteWorkerID) != _siteWorkerIDHandleMap.end();
}

bool E1BaseServerHandleManager::addSiteWorkerID(int32 siteWorkerID, int32 serverHandleID)
{
    B1AutoLock al(_siteWorkerIDHandleMapLock);
    if (_siteWorkerIDHandleMap.find(siteWorkerID) != _siteWorkerIDHandleMap.end()) {
        B1LOG("handle already added: site_worker_id[%d]", siteWorkerID);
        return false;
    }
    _siteWorkerIDHandleMap.insert(std::make_pair(siteWorkerID, serverHandleID));
    return true;
}

void E1BaseServerHandleManager::removeSiteWorkerID(int32 siteWorkerID)
{
    {
        B1AutoLock al(_siteWorkerIDHandleMapLock);
        auto itr = _siteWorkerIDHandleMap.find(siteWorkerID);
        if (itr != _siteWorkerIDHandleMap.end()) {
            _siteWorkerIDHandleMap.erase(itr);
            return;
        }
    }
    assert(false);
    B1LOG("unexceptionalError occurred on removeSiteWorkerID: site_worker_id[%d]", siteWorkerID);
}

int32 E1BaseServerHandleManager::getServerHandleID(int32 siteWorkerID) const
{
    B1AutoLock al(_siteWorkerIDHandleMapLock);
    auto itr = _siteWorkerIDHandleMap.find(siteWorkerID);
    if (itr == _siteWorkerIDHandleMap.end()) {
        return E1Consts::ID_INVALID;
    }
    return itr->second;
}
