//
// E1ServiceArbitrationMessageAnalyzerListener.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_SERVICE_ARBITRATION_MESSAGE_ANALYZER_LISTENER_H
#define _E1SERVICEARBITRATION_SERVICE_ARBITRATION_MESSAGE_ANALYZER_LISTENER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

namespace Ella {
    class E1ServiceArbitrationMessageAnalyzerListener {
    public:
        //  return true if message processing is complete.
        //  siteWorkerID: SiteWorkerID of the Worker on the other end of the E-base connection. requestNumber: 0 if not a Req.
#define DEFINE_MESSAGE_LISTENER_FUNC(c) virtual bool onMessage##c(const class c& data, int32 siteWorkerID, uint32 requestNumber)
#define DEFINE_MESSAGE_ANALYZER_LISTENER_FUNC(post_fix) \
    DEFINE_MESSAGE_LISTENER_FUNC(E1OASMsgSiteInfoReq) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1OASMsgSiteInfoRsp) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1OASMsgStandbyExcludeReq) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1OASMsgStandbyExcludeRsp) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1FASMsgEpochReq) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1FASMsgEpochRsp) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1FASMsgReplicaStateReq) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1FASMsgReplicaStateRsp) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1FASMsgEpochReplicaReq) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1FASMsgEpochReplicaRsp) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1ACSMsgPermitReq) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1ACSMsgPermitRsp) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1ACSMsgPermitReturnReq) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1ACSMsgPermitReturnRsp) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1ACSMsgHeldPermitsReq) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1ACSMsgHeldPermitsRsp) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1OASMsgRollCallReq) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1OASMsgRollCallRsp) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1OASMsgLeaderActiveNtf) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1OASMsgReplicaSnapshotReq) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1OASMsgReplicaSnapshotRsp) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1OASMsgPermitReplicaReq) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1OASMsgPermitReplicaRsp) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1OASMsgPermitReturnReplicaNtf) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1OASMsgOperatorStateReplicaReq) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1OASMsgOperatorStateReplicaRsp) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1RegistrationListMsg) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1LeaderConfigMsg) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1OperatorStateMsg) post_fix\
    DEFINE_MESSAGE_LISTENER_FUNC(E1ServerConfigMsg) post_fix\

    DEFINE_MESSAGE_ANALYZER_LISTENER_FUNC({ return true; });
#undef DEFINE_MESSAGE_ANALYZER_LISTENER_FUNC
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_SERVICE_ARBITRATION_MESSAGE_ANALYZER_LISTENER_H
