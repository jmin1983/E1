//
// E1ServiceArbitrationMessageAnalyzer.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1ACSMsgHeldPermitsReq.h"
#include "E1ACSMsgHeldPermitsRsp.h"
#include "E1ACSMsgPermitReq.h"
#include "E1ACSMsgPermitReturnReq.h"
#include "E1ACSMsgPermitReturnRsp.h"
#include "E1ACSMsgPermitRsp.h"
#include "E1FASMsgEpochReplicaReq.h"
#include "E1FASMsgEpochReplicaRsp.h"
#include "E1FASMsgEpochReq.h"
#include "E1FASMsgEpochRsp.h"
#include "E1FASMsgReplicaStateReq.h"
#include "E1FASMsgReplicaStateRsp.h"
#include "E1LeaderConfigMsg.h"
#include "E1OASMsgLeaderActiveNtf.h"
#include "E1OASMsgOperatorStateReplicaReq.h"
#include "E1OASMsgOperatorStateReplicaRsp.h"
#include "E1OASMsgPermitReplicaReq.h"
#include "E1OASMsgPermitReplicaRsp.h"
#include "E1OASMsgPermitReturnReplicaNtf.h"
#include "E1OASMsgReplicaSnapshotReq.h"
#include "E1OASMsgReplicaSnapshotRsp.h"
#include "E1OASMsgRollCallReq.h"
#include "E1OASMsgRollCallRsp.h"
#include "E1OASMsgSiteInfoReq.h"
#include "E1OASMsgSiteInfoRsp.h"
#include "E1OASMsgStandbyExcludeReq.h"
#include "E1OASMsgStandbyExcludeRsp.h"
#include "E1OperatorStateMsg.h"
#include "E1ServiceArbitrationMessageAnalyzer.h"
#include "E1ServiceArbitrationMessageAnalyzerListener.h"

#include <B1Base/B1Archive.h>

#include <E1Service/E1RegistrationListMsg.h>
#include <E1Service/E1ServerConfigMsg.h>

using namespace Ella;

E1ServiceArbitrationMessageAnalyzer::E1ServiceArbitrationMessageAnalyzer(E1ServiceArbitrationMessageAnalyzerListener* listener)
    : E1MessageAnalyzer()
    , _listener(listener)
{
}

E1ServiceArbitrationMessageAnalyzer::~E1ServiceArbitrationMessageAnalyzer()
{
}

int32 E1ServiceArbitrationMessageAnalyzer::messageCount() const
{
    return MSG_COUNTS;
}

bool E1ServiceArbitrationMessageAnalyzer::implInitialize()
{
    if (nullptr == _listener) {
        return false;
    }
#define INSERT_TABLE_VALUE(c) _messageTable.insert(std::make_pair(c::messageString().copy(), MAKE_MSG_ENUM(c)));
    INSERT_TABLE_VALUE(E1OASMsgSiteInfoReq);
    INSERT_TABLE_VALUE(E1OASMsgSiteInfoRsp);
    INSERT_TABLE_VALUE(E1OASMsgStandbyExcludeReq);
    INSERT_TABLE_VALUE(E1OASMsgStandbyExcludeRsp);
    INSERT_TABLE_VALUE(E1FASMsgEpochReq);
    INSERT_TABLE_VALUE(E1FASMsgEpochRsp);
    INSERT_TABLE_VALUE(E1FASMsgReplicaStateReq);
    INSERT_TABLE_VALUE(E1FASMsgReplicaStateRsp);
    INSERT_TABLE_VALUE(E1FASMsgEpochReplicaReq);
    INSERT_TABLE_VALUE(E1FASMsgEpochReplicaRsp);
    INSERT_TABLE_VALUE(E1ACSMsgPermitReq);
    INSERT_TABLE_VALUE(E1ACSMsgPermitRsp);
    INSERT_TABLE_VALUE(E1ACSMsgPermitReturnReq);
    INSERT_TABLE_VALUE(E1ACSMsgPermitReturnRsp);
    INSERT_TABLE_VALUE(E1ACSMsgHeldPermitsReq);
    INSERT_TABLE_VALUE(E1ACSMsgHeldPermitsRsp);
    INSERT_TABLE_VALUE(E1OASMsgRollCallReq);
    INSERT_TABLE_VALUE(E1OASMsgRollCallRsp);
    INSERT_TABLE_VALUE(E1OASMsgLeaderActiveNtf);
    INSERT_TABLE_VALUE(E1OASMsgReplicaSnapshotReq);
    INSERT_TABLE_VALUE(E1OASMsgReplicaSnapshotRsp);
    INSERT_TABLE_VALUE(E1OASMsgPermitReplicaReq);
    INSERT_TABLE_VALUE(E1OASMsgPermitReplicaRsp);
    INSERT_TABLE_VALUE(E1OASMsgPermitReturnReplicaNtf);
    INSERT_TABLE_VALUE(E1OASMsgOperatorStateReplicaReq);
    INSERT_TABLE_VALUE(E1OASMsgOperatorStateReplicaRsp);
    INSERT_TABLE_VALUE(E1RegistrationListMsg);
    INSERT_TABLE_VALUE(E1LeaderConfigMsg);
    INSERT_TABLE_VALUE(E1OperatorStateMsg);
    INSERT_TABLE_VALUE(E1ServerConfigMsg);
#undef INSERT_TABLE_VALUE
    return true;
}

auto E1ServiceArbitrationMessageAnalyzer::implAnalyzeMessage(int32 message, const B1Archive& archive, int32 siteWorkerID, uint32 requestNumber) const -> MESSAGE_RESULT
{
#define NOTIFY_LISTENER(c)\
    case MAKE_MSG_ENUM(c): {\
        c m;\
        archive.toObject(&m);\
        return _listener->onMessage##c(m, siteWorkerID, requestNumber) ? MESSAGE_COMPLETE : MESSAGE_INCOMPLETE;\
    }
    switch (message) {
        NOTIFY_LISTENER(E1OASMsgSiteInfoReq);
        NOTIFY_LISTENER(E1OASMsgSiteInfoRsp);
        NOTIFY_LISTENER(E1OASMsgStandbyExcludeReq);
        NOTIFY_LISTENER(E1OASMsgStandbyExcludeRsp);
        NOTIFY_LISTENER(E1FASMsgEpochReq);
        NOTIFY_LISTENER(E1FASMsgEpochRsp);
        NOTIFY_LISTENER(E1FASMsgReplicaStateReq);
        NOTIFY_LISTENER(E1FASMsgReplicaStateRsp);
        NOTIFY_LISTENER(E1FASMsgEpochReplicaReq);
        NOTIFY_LISTENER(E1FASMsgEpochReplicaRsp);
        NOTIFY_LISTENER(E1ACSMsgPermitReq);
        NOTIFY_LISTENER(E1ACSMsgPermitRsp);
        NOTIFY_LISTENER(E1ACSMsgPermitReturnReq);
        NOTIFY_LISTENER(E1ACSMsgPermitReturnRsp);
        NOTIFY_LISTENER(E1ACSMsgHeldPermitsReq);
        NOTIFY_LISTENER(E1ACSMsgHeldPermitsRsp);
        NOTIFY_LISTENER(E1OASMsgRollCallReq);
        NOTIFY_LISTENER(E1OASMsgRollCallRsp);
        NOTIFY_LISTENER(E1OASMsgLeaderActiveNtf);
        NOTIFY_LISTENER(E1OASMsgReplicaSnapshotReq);
        NOTIFY_LISTENER(E1OASMsgReplicaSnapshotRsp);
        NOTIFY_LISTENER(E1OASMsgPermitReplicaReq);
        NOTIFY_LISTENER(E1OASMsgPermitReplicaRsp);
        NOTIFY_LISTENER(E1OASMsgPermitReturnReplicaNtf);
        NOTIFY_LISTENER(E1OASMsgOperatorStateReplicaReq);
        NOTIFY_LISTENER(E1OASMsgOperatorStateReplicaRsp);
        NOTIFY_LISTENER(E1RegistrationListMsg);
        NOTIFY_LISTENER(E1LeaderConfigMsg);
        NOTIFY_LISTENER(E1OperatorStateMsg);
        NOTIFY_LISTENER(E1ServerConfigMsg);
        default:
            break;
    }
#undef NOTIFY_LISTENER
    return MESSAGE_IGNORED;
}
