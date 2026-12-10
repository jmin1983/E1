//
// E1OASService.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_OAS_SERVICE_H
#define _E1SERVICEARBITRATION_OAS_SERVICE_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1Lock.h>

#include <E1Network/E1BaseClientSessionMessageListener.h>
#include <E1Network/E1BaseServerSessionMessageListener.h>
#include <E1Service/E1BaseService.h>
#include <E1ServiceArbitration/E1ServiceArbitrationMessageAnalyzerListener.h>

#include <map>
#include <memory>

namespace Ella {
    class E1FASClient;
    class E1LeaderConfig;
    class E1OASServer;
    class E1OperatorState;
    class E1RegistrationList;
    class E1ServiceArbitrationMessageAnalyzer;
    //  OAS (basic operation): site info from FAS by W3, and the active leader role (permit table, Roll Call when the AS copy is not of this epoch).
    //  later: standby leaders and replication(W2), standby exclude, operator paths.
    class E1OASService : public E1BaseService
                       , protected E1BaseClientSessionMessageListener
                       , protected E1BaseServerSessionMessageListener
                       , protected E1ServiceArbitrationMessageAnalyzerListener {
    public:
        E1OASService(std::shared_ptr<E1ProductIdentifier> productIdentifier, int32 version, B1String&& buildDate, B1String&& systemName, B1String&& serverAddress);
        virtual ~E1OASService();
    private:
        enum ROLL_CALL {
            ROLL_CALL_NOT_ASKED = 0,
            ROLL_CALL_ASKED,
            ROLL_CALL_ANSWERED,
        };
        const B1String _serverAddress;
        std::shared_ptr<E1ServiceArbitrationMessageAnalyzer> _analyzer;
        std::shared_ptr<E1FASClient> _fasClient;
        std::shared_ptr<E1OASServer> _oasServer;
        mutable B1Lock _leaderLock;
        std::shared_ptr<E1RegistrationList> _registrationList;
        std::shared_ptr<E1LeaderConfig> _leaderConfig;
        std::shared_ptr<E1OperatorState> _operatorState;
        bool _active;
        bool _ready;    //  the permit table is valid: permits are issued.
        int32 _epoch;
        int32 _replicationNumber;
        std::map<int32, std::map<int32, int32> > _permitTable;  //  map<site_worker_id, map<resource_id, permit_number> >
        std::map<int32, int32> _rollCall;                       //  map<site_worker_id, ROLL_CALL>
        std::map<int32, uint32> _rollCallRequests;              //  map<site_worker_id, request_number>: request numbers are counted per session.
    private:
        void requestSiteInfo();
        void checkLeader();
        void startLeader(int32 epoch);
        void processRollCall();
        bool writePermits(int32 siteWorkerID);
        B1String workerIDOf(int32 siteWorkerID) const;
        bool isWithdrawn(int32 siteWorkerID) const;
        int32 heldCount(int32 resourceID, int32 exceptSiteWorkerID) const;
    private:
        void onClientSessionHelloResult(int32 handleID, int32 result, const B1String& reason) final;
        void onRecvClientDataTextMessage(int32 handleID, int32 siteWorkerID, B1String&& message) final;
        void onRecvClientDataTextMessageReq(int32 handleID, int32 siteWorkerID, uint32 requestNumber, B1String&& message) final;
        void onClientSessionRequestResult(int32 handleID, uint32 requestNumber, int32 result, B1String&& response) final;
        void onRecvServerDataTextMessageReq(int32 siteWorkerID, uint32 requestNumber, B1String&& message) final;
        void onServerSessionRequestResult(int32 siteWorkerID, uint32 requestNumber, int32 result, B1String&& response) final;
        bool onMessageE1RegistrationListMsg(const E1RegistrationListMsg& data, int32 siteWorkerID, uint32 requestNumber) final;
        bool onMessageE1LeaderConfigMsg(const E1LeaderConfigMsg& data, int32 siteWorkerID, uint32 requestNumber) final;
        bool onMessageE1OperatorStateMsg(const E1OperatorStateMsg& data, int32 siteWorkerID, uint32 requestNumber) final;
        bool onMessageE1OASMsgSiteInfoRsp(const E1OASMsgSiteInfoRsp& data, int32 siteWorkerID, uint32 requestNumber) final;
        bool onMessageE1OASMsgRollCallRsp(const E1OASMsgRollCallRsp& data, int32 siteWorkerID, uint32 requestNumber) final;
        bool onMessageE1ACSMsgPermitReq(const E1ACSMsgPermitReq& data, int32 siteWorkerID, uint32 requestNumber) final;
        bool onMessageE1ACSMsgPermitReturnReq(const E1ACSMsgPermitReturnReq& data, int32 siteWorkerID, uint32 requestNumber) final;
        bool onMessageE1ACSMsgHeldPermitsReq(const E1ACSMsgHeldPermitsReq& data, int32 siteWorkerID, uint32 requestNumber) final;
    protected:
        virtual int32 implResourceCapacity(int32 resourceID) const = 0;    //  from the layout of the product. -1 if the resource is unknown, 0 if no limit.
        virtual std::map<B1String, int32> implSiteInfoItemVersions() const { return std::map<B1String, int32>(); }  //  map<product item name, version held>
        virtual void implOnRecvSiteInfoItem(const B1String& message) {} //  product item message from FAS.
    protected:
        bool implStart() override;
        bool implWorking() override;
        void implStop() override;
    public:
        bool isActiveLeader() const;
        bool isLeaderReady() const;
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_OAS_SERVICE_H
