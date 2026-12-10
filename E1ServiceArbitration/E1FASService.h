//
// E1FASService.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_FAS_SERVICE_H
#define _E1SERVICEARBITRATION_FAS_SERVICE_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1Lock.h>

#include <E1Network/E1BaseServerSessionMessageListener.h>
#include <E1Service/E1BaseService.h>
#include <E1ServiceArbitration/E1ServiceArbitrationMessageAnalyzerListener.h>

#include <memory>

namespace Ella {
    class E1FASServer;
    class E1LeaderConfig;
    class E1NotifiableObject;
    class E1OperatorState;
    class E1RegistrationList;
    class E1ServiceArbitrationMessageAnalyzer;
    //  FAS (basic operation): LeaderConfig from the registration list, epoch issued alone, site info items to the OAS of each Worker by W3.
    //  later: Active/Stand-by servers, leader failure, approval waiting list, standby exclude.
    class E1FASService : public E1BaseService
                       , protected E1BaseServerSessionMessageListener
                       , protected E1ServiceArbitrationMessageAnalyzerListener {
    public:
        E1FASService(std::shared_ptr<E1ProductIdentifier> productIdentifier, int32 version, B1String&& buildDate, B1String&& systemName);
        virtual ~E1FASService();
    private:
        std::shared_ptr<E1ServiceArbitrationMessageAnalyzer> _analyzer;
        std::shared_ptr<E1FASServer> _fasServer;
        mutable B1Lock _siteInfoLock;
        std::shared_ptr<E1RegistrationList> _registrationList;
        std::shared_ptr<E1LeaderConfig> _leaderConfig;
        std::shared_ptr<E1OperatorState> _operatorState;
    private:
        bool loadSiteInfo();
        bool makeLeaderConfig();
        std::shared_ptr<const E1NotifiableObject> siteInfoItem(const B1String& name, int32* version) const;
    private:
        void onRecvServerDataTextMessage(int32 siteWorkerID, B1String&& message) final;
        void onRecvServerDataTextMessageReq(int32 siteWorkerID, uint32 requestNumber, B1String&& message) final;
        void onServerSessionRequestResult(int32 siteWorkerID, uint32 requestNumber, int32 result, B1String&& response) final;
        bool onMessageE1OASMsgSiteInfoReq(const E1OASMsgSiteInfoReq& data, int32 siteWorkerID, uint32 requestNumber) final;
    protected:
        //  product items (ex. "Layout"): the object and its version. nullptr if the name is unknown.
        virtual std::shared_ptr<const E1NotifiableObject> implSiteInfoItem(const B1String& name, int32* version) const { return nullptr; }
    protected:
        bool implStart() override;
        void implStop() override;
    public:
        static const B1String& registrationListItemName();
        static const B1String& leaderConfigItemName();
        static const B1String& operatorStateItemName();
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_FAS_SERVICE_H
