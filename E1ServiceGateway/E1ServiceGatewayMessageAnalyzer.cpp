//
// E1ServiceGatewayMessageAnalyzer.cpp
//
// Library: E1ServiceGateway
// Package: E1ServiceGateway
// Module:  E1ServiceGateway
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceGateway.h"
#include "E1OGSMsgSnapshotBeginNtf.h"
#include "E1OGSMsgSnapshotEndNtf.h"
#include "E1ServiceGatewayMessageAnalyzer.h"
#include "E1ServiceGatewayMessageAnalyzerListener.h"

#include <B1Base/B1Archive.h>

#include <E1Message/E1MsgAlarmClearReq.h>
#include <E1Message/E1MsgAlarmClearRsp.h>
#include <E1Message/E1MsgAlarmNtf.h>
#include <E1Message/E1MsgEventNtf.h>
#include <E1Message/E1ServiceInfoMsg.h>

using namespace Ella;

E1ServiceGatewayMessageAnalyzer::E1ServiceGatewayMessageAnalyzer(E1ServiceGatewayMessageAnalyzerListener* listener)
    : E1MessageAnalyzer()
    , _listener(listener)
{
}

E1ServiceGatewayMessageAnalyzer::~E1ServiceGatewayMessageAnalyzer()
{
}

int32 E1ServiceGatewayMessageAnalyzer::messageCount() const
{
    return MSG_COUNTS;
}

bool E1ServiceGatewayMessageAnalyzer::implInitialize()
{
    if (nullptr == _listener) {
        return false;
    }
#define INSERT_TABLE_VALUE(c) _messageTable.insert(std::make_pair(c::messageString().copy(), MAKE_MSG_ENUM(c)));
    INSERT_TABLE_VALUE(E1MsgAlarmNtf);
    INSERT_TABLE_VALUE(E1MsgAlarmClearReq);
    INSERT_TABLE_VALUE(E1MsgAlarmClearRsp);
    INSERT_TABLE_VALUE(E1MsgEventNtf);
    INSERT_TABLE_VALUE(E1ServiceInfoMsg);
    INSERT_TABLE_VALUE(E1OGSMsgSnapshotBeginNtf);
    INSERT_TABLE_VALUE(E1OGSMsgSnapshotEndNtf);
#undef INSERT_TABLE_VALUE
    return true;
}

auto E1ServiceGatewayMessageAnalyzer::implAnalyzeMessage(int32 message, const B1Archive& archive, int32 siteWorkerID, uint32 requestNumber) const -> MESSAGE_RESULT
{
#define NOTIFY_LISTENER(c)\
    case MAKE_MSG_ENUM(c): {\
        c m;\
        archive.toObject(&m);\
        return _listener->onMessage##c(m, siteWorkerID, requestNumber) ? MESSAGE_COMPLETE : MESSAGE_INCOMPLETE;\
    }
    switch (message) {
        NOTIFY_LISTENER(E1MsgAlarmNtf);
        NOTIFY_LISTENER(E1MsgAlarmClearReq);
        NOTIFY_LISTENER(E1MsgAlarmClearRsp);
        NOTIFY_LISTENER(E1MsgEventNtf);
        NOTIFY_LISTENER(E1ServiceInfoMsg);
        NOTIFY_LISTENER(E1OGSMsgSnapshotBeginNtf);
        NOTIFY_LISTENER(E1OGSMsgSnapshotEndNtf);
        default:
            break;
    }
#undef NOTIFY_LISTENER
    return MESSAGE_IGNORED;
}
