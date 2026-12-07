//
// E1FASStandbyClient.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_FAS_STANDBY_CLIENT_H
#define _E1SERVICEARBITRATION_FAS_STANDBY_CLIENT_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Network/E1BaseClient.h>

namespace Ella {
    class E1BaseClientSessionMessageListener;
    class E1FASMsgEpochReplicaReq;
    class E1NotifiableObject;
    //  W8: Active FAS -> Stand-by FAS.
    class E1FASStandbyClient : public E1BaseClient {
    public:
        E1FASStandbyClient(int32 maxAliveCount, int32 aliveInterval, E1BaseClientSessionMessageListener* listener);
        virtual ~E1FASStandbyClient();
    protected:
        E1BaseClientSessionMessageListener* _listener;
    protected:
        virtual B1BaseClientSession* createE1BaseClientSession(B1ClientSocket* clientSocket, void* param) override;
    public:
        SEND_RESULT sendSiteInfoItem(int32 handleID, const E1NotifiableObject& item);   //  the whole item, not filtered by the receiving Worker.
        uint32 sendEpochReplicaReq(int32 handleID, const E1FASMsgEpochReplicaReq& req, uint32 timeout);  //  return request number, 0 if not sent.
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_FAS_STANDBY_CLIENT_H
