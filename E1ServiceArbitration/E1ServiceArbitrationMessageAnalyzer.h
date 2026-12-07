//
// E1ServiceArbitrationMessageAnalyzer.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_SERVICE_ARBITRATION_MESSAGE_ANALYZER_H
#define _E1SERVICEARBITRATION_SERVICE_ARBITRATION_MESSAGE_ANALYZER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Message/E1MessageAnalyzer.h>

namespace Ella {
    class E1ServiceArbitrationMessageAnalyzerListener;
    //  When adding a new message: E1ServiceArbitrationMessageAnalyzerListener, enum MSG, implInitialize(), implAnalyzeMessage().
    class E1ServiceArbitrationMessageAnalyzer : public E1MessageAnalyzer {
    public:
        E1ServiceArbitrationMessageAnalyzer(E1ServiceArbitrationMessageAnalyzerListener* listener);
        virtual ~E1ServiceArbitrationMessageAnalyzer();
    protected:
#define MAKE_MSG_ENUM(c) MSG_##c
        enum MSG {
            MSG_UNKNOWN = -1,
            MAKE_MSG_ENUM(E1OASMsgSiteInfoReq),
            MAKE_MSG_ENUM(E1OASMsgSiteInfoRsp),
            MAKE_MSG_ENUM(E1OASMsgStandbyExcludeReq),
            MAKE_MSG_ENUM(E1OASMsgStandbyExcludeRsp),
            MAKE_MSG_ENUM(E1FASMsgEpochReq),
            MAKE_MSG_ENUM(E1FASMsgEpochRsp),
            MAKE_MSG_ENUM(E1FASMsgReplicaStateReq),
            MAKE_MSG_ENUM(E1FASMsgReplicaStateRsp),
            MAKE_MSG_ENUM(E1FASMsgEpochReplicaReq),
            MAKE_MSG_ENUM(E1FASMsgEpochReplicaRsp),
            MAKE_MSG_ENUM(E1ACSMsgPermitReq),
            MAKE_MSG_ENUM(E1ACSMsgPermitRsp),
            MAKE_MSG_ENUM(E1ACSMsgPermitReturnReq),
            MAKE_MSG_ENUM(E1ACSMsgPermitReturnRsp),
            MAKE_MSG_ENUM(E1ACSMsgHeldPermitsReq),
            MAKE_MSG_ENUM(E1ACSMsgHeldPermitsRsp),
            MAKE_MSG_ENUM(E1OASMsgRollCallReq),
            MAKE_MSG_ENUM(E1OASMsgRollCallRsp),
            MAKE_MSG_ENUM(E1OASMsgLeaderActiveNtf),
            MAKE_MSG_ENUM(E1OASMsgReplicaSnapshotReq),
            MAKE_MSG_ENUM(E1OASMsgReplicaSnapshotRsp),
            MAKE_MSG_ENUM(E1OASMsgPermitReplicaReq),
            MAKE_MSG_ENUM(E1OASMsgPermitReplicaRsp),
            MAKE_MSG_ENUM(E1OASMsgPermitReturnReplicaNtf),
            MAKE_MSG_ENUM(E1OASMsgOperatorStateReplicaReq),
            MAKE_MSG_ENUM(E1OASMsgOperatorStateReplicaRsp),
            MAKE_MSG_ENUM(E1RegistrationListMsg),
            MAKE_MSG_ENUM(E1LeaderConfigMsg),
            MAKE_MSG_ENUM(E1OperatorStateMsg),
            MAKE_MSG_ENUM(E1ServerConfigMsg),
            MSG_COUNTS,
        };
    protected:
        E1ServiceArbitrationMessageAnalyzerListener* _listener;
    protected:
        int32 messageCount() const final;
        bool implInitialize() final;
        MESSAGE_RESULT implAnalyzeMessage(int32 message, const B1Archive& archive, int32 siteWorkerID, uint32 requestNumber) const final;
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_SERVICE_ARBITRATION_MESSAGE_ANALYZER_H
