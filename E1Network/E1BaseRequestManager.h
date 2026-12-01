//
// E1BaseRequestManager.h
//
// Library: E1Network
// Package: E1Network
// Module:  E1Network
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1NETWORK_BASE_REQUEST_MANAGER_H
#define _E1NETWORK_BASE_REQUEST_MANAGER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1Lock.h>

#include <list>
#include <map>

namespace Ella {
    //  requests of one connection waiting for the response. no retransmission: the service decides whether to send again.
    class E1BaseRequestManager {
    public:
        E1BaseRequestManager();
        virtual ~E1BaseRequestManager();
    protected:
        struct Request {
            Request(uint64 sentTick, uint32 timeout) : _sentTick(sentTick), _timeout(timeout) {}
            uint64 _sentTick;
            uint32 _timeout;
        };
    protected:
        mutable B1Lock _requestsLock;
        uint32 _lastRequestNumber;
        std::map<uint32, Request> _requests;    //  map<request_number, request>
    public:
        uint32 addRequest(uint32 timeout);
        bool removeRequest(uint32 requestNumber);   //  return false if not waiting.
        std::list<uint32> removeTimedOutRequests();
        std::list<uint32> removeAllRequests();
    };
}   //  !Ella

#endif  // !_E1NETWORK_BASE_REQUEST_MANAGER_H
