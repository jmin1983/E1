//
// E1BaseServerHandleManager.h
//
// Library: E1Network
// Package: E1Network
// Module:  E1Network
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1NETWORK_BASE_SERVER_HANDLE_MANAGER_H
#define _E1NETWORK_BASE_SERVER_HANDLE_MANAGER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1Lock.h>

#include <map>

namespace Ella {
    //  same as D1BaseServerHandleManager. id is SiteWorkerID.
    class E1BaseServerHandleManager {
    public:
        E1BaseServerHandleManager();
        virtual ~E1BaseServerHandleManager();
    protected:
        std::map<int32, int32> _idHandleMap;  //  map<site_worker_id, server_handle_id>
        mutable B1Lock _idHandleMapLock;
    public:
        bool containsID(int32 id) const;
        bool addID(int32 id, int32 serverHandleID);
        void removeID(int32 id);
        int32 getServerHandleID(int32 id) const;
    };
}   //  !Ella

#endif  // !_E1NETWORK_BASE_SERVER_HANDLE_MANAGER_H
