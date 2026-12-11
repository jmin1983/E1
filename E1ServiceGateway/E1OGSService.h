//
// E1OGSService.h
//
// Library: E1ServiceGateway
// Package: E1ServiceGateway
// Module:  E1ServiceGateway
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEGATEWAY_OGS_SERVICE_H
#define _E1SERVICEGATEWAY_OGS_SERVICE_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1Lock.h>

#include <E1Network/E1BaseClientSessionMessageListener.h>
#include <E1Service/E1BaseService.h>
#include <E1ServiceGateway/E1ServiceGatewayMessageAnalyzerListener.h>

#include <map>
#include <memory>
#include <set>

namespace Ella {
    class E1BaseMessageRsp;
    class E1FGSClient;
    class E1ServiceGatewayMessageAnalyzer;
    //  OGS (basic operation): forwards "AlarmEvent" (essential) and "UpdateState" of the local AS to FGS by W4,
    //  and FGS messages to the local services through "<service name>Subscribing".
    //  a state is sent at most once per CONSTS_STATE_MIN_INTERVAL for each MessageID (the latest one is kept),
    //  and the latest of each state is sent again as a snapshot after connected.
    //  later: alarms in the snapshot, detail report on request.
    class E1OGSService : public E1BaseService
                       , protected E1BaseClientSessionMessageListener
                       , protected E1ServiceGatewayMessageAnalyzerListener {
    public:
        E1OGSService(std::shared_ptr<E1ProductIdentifier> productIdentifier, int32 version, B1String&& buildDate, B1String&& systemName, B1String&& serverAddress);
        virtual ~E1OGSService();
    private:
        enum CONSTS {
            CONSTS_FGS_HANDLE_ID = 1,
            CONSTS_MAX_ALIVE_COUNT = 3,
            CONSTS_ALIVE_INTERVAL = 2000,
            CONSTS_STATE_MIN_INTERVAL = 1000,
        };
        const B1String _serverAddress;
        std::shared_ptr<E1ServiceGatewayMessageAnalyzer> _analyzer;
        std::shared_ptr<E1FGSClient> _fgsClient;
        B1Lock _statesLock;
        std::map<B1String, B1String> _latestStates;     //  map<message_id, message>
        std::map<B1String, uint64> _stateSentTicks;     //  map<message_id, tick>
        std::set<B1String> _waitingStates;              //  message_ids not sent yet because of CONSTS_STATE_MIN_INTERVAL.
        std::map<std::pair<int32, int64>, B1String> _currentAlarms; //  map<pair<service_id, serial_number>, message>: alarms not cleared.
    private:
        void forwardAlarmEvent(const B1String& message);
        void forwardState(const B1String& message);
        void sendWaitingStates();
        void sendSnapshot();
    private:
        void onClientSessionHelloResult(int32 handleID, int32 result, const B1String& reason) final;
        void onRecvClientDataTextMessage(int32 handleID, int32 siteWorkerID, B1String&& message) final;
        void onRecvClientDataTextMessageReq(int32 handleID, int32 siteWorkerID, uint32 requestNumber, B1String&& message) final;
        bool onMessageE1MsgAlarmClearReq(const E1MsgAlarmClearReq& data, int32 siteWorkerID, uint32 requestNumber) final;
    protected:
        std::set<B1String> implSubscribeChannels() const override;
        void implOnRecvMessagePublish(const B1String& channel, const B1String& message) override;
        virtual void implOnRecvServerMessage(const B1String& message, uint32 requestNumber) {}  //  product message from FGS. requestNumber: 0 if not a Req.
        virtual void implOnRecvLocalMessage(const B1String& message) {}                         //  product message to OGS on the local AS.
    protected:
        bool implStart() override;
        bool implWorking() override;
        void implStop() override;
    protected:
        bool sendMessageRsp(uint32 requestNumber, const E1BaseMessageRsp& message);    //  to FGS.
        bool publishToService(const B1String& serviceName, const B1String& message);    //  to "<service name>Subscribing" of the local AS.
    };
}   //  !Ella

#endif  // !_E1SERVICEGATEWAY_OGS_SERVICE_H
