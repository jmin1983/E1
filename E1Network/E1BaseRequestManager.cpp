//
// E1BaseRequestManager.cpp
//
// Library: E1Network
// Package: E1Network
// Module:  E1Network
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Network.h"
#include "E1BaseProtocol.h"
#include "E1BaseRequestManager.h"

#include <B1Base/B1TickUtil.h>

using namespace Ella;

E1BaseRequestManager::E1BaseRequestManager()
    : _requestsLock()
    , _lastRequestNumber(E1BaseProtocol::REQUEST_NUMBER_NONE)
    , _requests()
{
}

E1BaseRequestManager::~E1BaseRequestManager()
{
}

uint32 E1BaseRequestManager::addRequest(uint32 timeout)
{
    B1AutoLock al(_requestsLock);
    if (E1BaseProtocol::REQUEST_NUMBER_NONE == ++_lastRequestNumber) {
        ++_lastRequestNumber;
    }
    _requests.erase(_lastRequestNumber);
    _requests.emplace(_lastRequestNumber, Request(B1TickUtil::currentTick(), timeout));
    return _lastRequestNumber;
}

bool E1BaseRequestManager::removeRequest(uint32 requestNumber)
{
    B1AutoLock al(_requestsLock);
    return _requests.erase(requestNumber) > 0;
}

std::list<uint32> E1BaseRequestManager::removeTimedOutRequests()
{
    std::list<uint32> requestNumbers;
    const uint64 now = B1TickUtil::currentTick();
    B1AutoLock al(_requestsLock);
    for (auto itr = _requests.begin(); itr != _requests.end();) {
        if (B1TickUtil::diffTick(itr->second._sentTick, now) >= itr->second._timeout) {
            requestNumbers.push_back(itr->first);
            itr = _requests.erase(itr);
        }
        else {
            ++itr;
        }
    }
    return requestNumbers;
}

std::list<uint32> E1BaseRequestManager::removeAllRequests()
{
    std::list<uint32> requestNumbers;
    B1AutoLock al(_requestsLock);
    for (const auto& requestsPair : _requests) {
        requestNumbers.push_back(requestsPair.first);
    }
    _requests.clear();
    return requestNumbers;
}
