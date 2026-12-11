//
// E1FGSService.h
//
// Library: E1ServiceGateway
// Package: E1ServiceGateway
// Module:  E1ServiceGateway
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEGATEWAY_FGS_SERVICE_H
#define _E1SERVICEGATEWAY_FGS_SERVICE_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1Lock.h>

#include <E1Network/E1BaseServerSessionMessageListener.h>
#include <E1Service/E1BaseService.h>
#include <E1ServiceGateway/E1ServiceGatewayMessageAnalyzerListener.h>

#include <map>
#include <memory>
#include <set>

namespace Ella {
    class E1BaseMessageReq;
    class E1FGSServer;
    class E1MsgAlarmNtf;
    class E1ServiceGatewayMessageAnalyzer;
    //  FGS (basic operation): alarms and events from the OGS of each Worker by W4 are published to the server AS with the SiteWorkerID.
    //  product messages and request results go to the product. a product state is written by the product to "Worker<data name>:<SiteWorkerID>".
    //  "Worker" keys are removed when FGS starts, and those of a Worker when its snapshot begins.
    //  later: alarms in the snapshot, 'Worker disconnected' alarm, Active/Stand-by.
    class E1FGSService : public E1BaseService
                       , protected E1BaseServerSessionMessageListener
                       , protected E1ServiceGatewayMessageAnalyzerListener {
    public:
        E1FGSService(std::shared_ptr<E1ProductIdentifier> productIdentifier, int32 version, B1String&& buildDate, B1String&& systemName);
        virtual ~E1FGSService();
    private:
        enum CONSTS {
            CONSTS_MAX_ALIVE_COUNT = 3,
            CONSTS_ALIVE_INTERVAL = 2000,
        };
        std::shared_ptr<E1ServiceGatewayMessageAnalyzer> _analyzer;
        std::shared_ptr<E1FGSServer> _fgsServer;
        B1Lock _workerAlarmsLock;
        std::map<int32, std::map<std::pair<int32, int64>, std::shared_ptr<E1MsgAlarmNtf> > > _workerAlarms;   //  map<site_worker_id, map<pair<service_id, serial_number>, alarm not cleared> >
        std::map<int32, std::set<std::pair<int32, int64> > > _snapshotAlarms;   //  map<site_worker_id, alarms in the snapshot being received>
    private:
        void onRecvServerDataTextMessage(int32 siteWorkerID, B1String&& message) final;
        void onRecvServerDataTextMessageReq(int32 siteWorkerID, uint32 requestNumber, B1String&& message) final;
        void onServerSessionRequestResult(int32 siteWorkerID, uint32 requestNumber, int32 result, B1String&& response) final;
        bool onMessageE1MsgAlarmNtf(const E1MsgAlarmNtf& data, int32 siteWorkerID, uint32 requestNumber) final;
        bool onMessageE1MsgAlarmClearRsp(const E1MsgAlarmClearRsp& data, int32 siteWorkerID, uint32 requestNumber) final;
        bool onMessageE1MsgEventNtf(const E1MsgEventNtf& data, int32 siteWorkerID, uint32 requestNumber) final;
        bool onMessageE1OGSMsgSnapshotBeginNtf(const E1OGSMsgSnapshotBeginNtf& data, int32 siteWorkerID, uint32 requestNumber) final;
        bool onMessageE1OGSMsgSnapshotEndNtf(const E1OGSMsgSnapshotEndNtf& data, int32 siteWorkerID, uint32 requestNumber) final;
    private:
        void removeWorkerStates(const B1String& pattern);
        void publishWorkerAlarm(const E1MsgAlarmNtf& data, int32 siteWorkerID, bool cleared);
    protected:
        virtual void implOnRecvWorkerMessage(int32 siteWorkerID, const B1String& message, uint32 requestNumber) {}  //  product message. requestNumber: 0 if not a Req.
        virtual void implOnWorkerRequestResult(int32 siteWorkerID, uint32 requestNumber, int32 result, B1String&& response) {}  //  E1BaseProtocol::REQUEST_RESULT.
    protected:
        bool implStart() override;
        void implStop() override;
    protected:
        uint32 sendMessageReq(int32 siteWorkerID, const E1BaseMessageReq& message, uint32 timeout); //  return request number, 0 if not sent: fails at once if disconnected.
        bool isWorkerConnected(int32 siteWorkerID) const;   //  W4 session of the Worker is accepted.
    };
}   //  !Ella

#endif  // !_E1SERVICEGATEWAY_FGS_SERVICE_H
