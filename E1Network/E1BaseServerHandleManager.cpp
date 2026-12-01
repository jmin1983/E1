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

using namespace Ella;

E1BaseServerHandleManager::E1BaseServerHandleManager()
{
}

E1BaseServerHandleManager::~E1BaseServerHandleManager()
{
}

bool E1BaseServerHandleManager::containsID(int32 id) const
{
    B1AutoLock al(_idHandleMapLock);
    return _idHandleMap.find(id) != _idHandleMap.end();
}

bool E1BaseServerHandleManager::addID(int32 id, int32 serverHandleID)
{
    B1AutoLock al(_idHandleMapLock);
    if (_idHandleMap.find(id) != _idHandleMap.end()) {
        B1LOG("handle already added: id[%d]", id);
        return false;
    }
    _idHandleMap.insert(std::make_pair(id, serverHandleID));
    return true;
}

void E1BaseServerHandleManager::removeID(int32 id)
{
    {
        B1AutoLock al(_idHandleMapLock);
        auto itr = _idHandleMap.find(id);
        if (itr != _idHandleMap.end()) {
            _idHandleMap.erase(itr);
            return;
        }
    }
    assert(false);
    B1LOG("unexceptionalError occurred on removeID: id[%d]", id);
}

int32 E1BaseServerHandleManager::getServerHandleID(int32 id) const
{
    B1AutoLock al(_idHandleMapLock);
    auto itr = _idHandleMap.find(id);
    if (itr == _idHandleMap.end()) {
        return -1;
    }
    return itr->second;
}
