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

#include <E1Network/E1BaseServerSessionMessageListener.h>
#include <E1Service/E1BaseService.h>
#include <E1ServiceGateway/E1ServiceGatewayMessageAnalyzerListener.h>

#include <memory>

namespace Ella {
    class E1BaseMessageReq;
    class E1FGSServer;
    class E1ServiceGatewayMessageAnalyzer;
    //  FGS (basic operation): alarms and events from the OGS of each Worker by W4 are published to the server AS with the SiteWorkerID.
    //  product messages and request results go to the product. later: states and snapshot, 'Worker disconnected' alarm, Active/Stand-by.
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
    private:
        void onRecvServerDataTextMessage(int32 siteWorkerID, B1String&& message) final;
        void onRecvServerDataTextMessageReq(int32 siteWorkerID, uint32 requestNumber, B1String&& message) final;
        void onServerSessionRequestResult(int32 siteWorkerID, uint32 requestNumber, int32 result, B1String&& response) final;
        bool onMessageE1MsgAlarmNtf(const E1MsgAlarmNtf& data, int32 siteWorkerID, uint32 requestNumber) final;
        bool onMessageE1MsgAlarmClearRsp(const E1MsgAlarmClearRsp& data, int32 siteWorkerID, uint32 requestNumber) final;
        bool onMessageE1MsgEventNtf(const E1MsgEventNtf& data, int32 siteWorkerID, uint32 requestNumber) final;
    protected:
        virtual void implOnRecvWorkerMessage(int32 siteWorkerID, const B1String& message, uint32 requestNumber) {}  //  product message. requestNumber: 0 if not a Req.
        virtual void implOnWorkerRequestResult(int32 siteWorkerID, uint32 requestNumber, int32 result, B1String&& response) {}  //  E1BaseProtocol::REQUEST_RESULT.
    protected:
        bool implStart() override;
        void implStop() override;
    protected:
        uint32 sendMessageReq(int32 siteWorkerID, const E1BaseMessageReq& message, uint32 timeout); //  return request number, 0 if not sent: fails at once if disconnected.
    };
}   //  !Ella

#endif  // !_E1SERVICEGATEWAY_FGS_SERVICE_H
