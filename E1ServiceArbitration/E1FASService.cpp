//
// E1FASService.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1FASServer.h"
#include "E1FASService.h"
#include "E1LeaderConfig.h"
#include "E1OASMsgSiteInfoReq.h"
#include "E1OASMsgSiteInfoRsp.h"
#include "E1OperatorState.h"
#include "E1ServiceArbitrationMessageAnalyzer.h"

#include <E1Base/E1Consts.h>
#include <E1Base/E1ProductIdentifier.h>
#include <E1Service/E1RegisteredWorker.h>
#include <E1Service/E1RegistrationList.h>

#include <limits>

using namespace Ella;

namespace {
    enum CONSTS {
        CONSTS_MAX_ALIVE_COUNT = 3,
        CONSTS_ALIVE_INTERVAL = 2000,
    };
    E1RegisteredWorker copyWorker(const E1RegisteredWorker& worker)
    {
        E1RegisteredWorker result;
        result.setSiteWorkerID(worker.siteWorkerID());
        result.setWorkerID(worker.workerID().copy());
        result.setIP(worker.ip().copy());
        result.setType(worker.type());
        result.setControllerType(worker.controllerType());
        result.setWithdrawn(worker.isWithdrawn());
        return result;
    }
    int32 nextVersion(int32 version)
    {
        return version <= 0 || version >= std::numeric_limits<int32>::max() ? 1 : version + 1;
    }
}

E1FASService::E1FASService(std::shared_ptr<E1ProductIdentifier> productIdentifier, int32 version, B1String&& buildDate, B1String&& systemName)
    : E1BaseService(productIdentifier, version, std::move(buildDate), std::move(systemName))
    , E1BaseServerSessionMessageListener()
    , E1ServiceArbitrationMessageAnalyzerListener()
    , _analyzer()
    , _fasServer()
    , _siteInfoLock()
    , _registrationList()
    , _leaderConfig()
    , _operatorState()
{
}

E1FASService::~E1FASService()
{
}

bool E1FASService::loadSiteInfo()
{
    auto registrationList = std::make_shared<E1RegistrationList>();
    if (registrationList->readFromRedis(redisDirectClient()) != true) {
        B1LOG("no registration list in the AS");
        return false;
    }
    auto leaderConfig = std::make_shared<E1LeaderConfig>();
    if (leaderConfig->readFromRedis(redisDirectClient()) != true) {
        leaderConfig = std::make_shared<E1LeaderConfig>();
    }
    auto operatorState = std::make_shared<E1OperatorState>();
    if (operatorState->readFromRedis(redisDirectClient()) != true) {
        operatorState = std::make_shared<E1OperatorState>();
        operatorState->setVersion(1);
        operatorState->writeToRedisNow(redisDirectClient());
    }
    B1AutoLock al(_siteInfoLock);
    _registrationList = registrationList;
    _leaderConfig = leaderConfig;
    _operatorState = operatorState;
    B1LOG("site info loaded: registration_list_version[%d], workers[%u], leader_config_version[%d], epoch[%d], operator_state_version[%d]",
          registrationList->version(), static_cast<uint32>(registrationList->workers().size()), leaderConfig->version(), leaderConfig->epoch(), operatorState->version());
    return true;
}

bool E1FASService::makeLeaderConfig()
{
    std::shared_ptr<const E1RegistrationList> registrationList;
    std::shared_ptr<const E1LeaderConfig> oldConfig;
    {
        B1AutoLock al(_siteInfoLock);
        registrationList = _registrationList;
        oldConfig = _leaderConfig;
    }
    auto config = std::make_shared<E1LeaderConfig>();
    config->setVersion(nextVersion(oldConfig->version()));
    config->setEpoch(oldConfig->epoch() + 1);
    int32 activeSiteWorkerID = E1Consts::ID_INVALID;
    for (const auto& worker : registrationList->workers()) {
        if (worker.isWithdrawn() || productIdentifier()->isLeaderCandidateType(worker.type()) != true) {
            continue;
        }
        if (E1Consts::ID_INVALID == activeSiteWorkerID || worker.siteWorkerID() < activeSiteWorkerID) {
            activeSiteWorkerID = worker.siteWorkerID();
        }
        config->addLeader(copyWorker(worker));
    }
    config->setActiveSiteWorkerID(activeSiteWorkerID);
    if (config->writeToRedisNow(redisDirectClient()) != true) {
        B1LOG("write leader config failed");
        return false;
    }
    B1LOG("leader config: version[%d], epoch[%d], active_site_worker_id[%d], leaders[%u]",
          config->version(), config->epoch(), config->activeSiteWorkerID(), static_cast<uint32>(config->leaders().size()));
    if (E1Consts::ID_INVALID == activeSiteWorkerID) {
        B1LOG("no leader candidate in the registration list: no new permit until a leader candidate is registered");
    }
    B1AutoLock al(_siteInfoLock);
    _leaderConfig = config;
    return true;
}

auto E1FASService::siteInfoItem(const B1String& name, int32* version) const -> std::shared_ptr<const E1NotifiableObject>
{
    {
        B1AutoLock al(_siteInfoLock);
        if (name == registrationListItemName()) {
            *version = _registrationList->version();
            return _registrationList;
        }
        if (name == leaderConfigItemName()) {
            *version = _leaderConfig->version();
            return _leaderConfig;
        }
        if (name == operatorStateItemName()) {
            *version = _operatorState->version();
            return _operatorState;
        }
    }
    return implSiteInfoItem(name, version);
}

void E1FASService::onRecvServerDataTextMessage(int32 siteWorkerID, B1String&& message)
{
    _analyzer->analyzeMessage(message, siteWorkerID);
}

void E1FASService::onRecvServerDataTextMessageReq(int32 siteWorkerID, uint32 requestNumber, B1String&& message)
{
    _analyzer->analyzeMessage(message, siteWorkerID, requestNumber);
}

void E1FASService::onServerSessionRequestResult(int32 siteWorkerID, uint32 requestNumber, int32 result, B1String&& response)
{
    if (E1BaseProtocol::REQUEST_RESULT_SUCCESS != result) {
        B1LOG("request failed: site_worker_id[%d], request_number[%u], result[%d]", siteWorkerID, requestNumber, result);
        return;
    }
    _analyzer->analyzeMessage(response, siteWorkerID, requestNumber);
}

bool E1FASService::onMessageE1OASMsgSiteInfoReq(const E1OASMsgSiteInfoReq& data, int32 siteWorkerID, uint32 requestNumber)
{
    int32 version = 0;
    auto item = siteInfoItem(data.name(), &version);
    E1OASMsgSiteInfoRsp rsp;
    rsp.setName(data.name().copy());
    rsp.setVersion(version);
    if (nullptr == item) {
        rsp.setResult(E1OASMsgSiteInfoRsp::RESULT_UNSUPPORTED);
    }
    else {
        if (data.version() != version) {
            _fasServer->sendSiteInfoItem(siteWorkerID, *item);
        }
        rsp.setResult(E1OASMsgSiteInfoRsp::RESULT_SUCCESS);
    }
    B1LOG("site info requested: site_worker_id[%d], name[%s], version[%d], current_version[%d]", siteWorkerID, data.name().cString(), data.version(), version);
    _fasServer->sendSiteInfoRsp(siteWorkerID, requestNumber, rsp);
    return true;
}

bool E1FASService::implStart()
{
    if (E1BaseService::implStart() != true) {
        return false;
    }
    _analyzer = std::make_shared<E1ServiceArbitrationMessageAnalyzer>(static_cast<E1ServiceArbitrationMessageAnalyzerListener*>(this));
    if (_analyzer->initialize() != true) {
        B1LOG("initialize analyzer failed");
        return false;
    }
    if (loadSiteInfo() != true || makeLeaderConfig() != true) {
        return false;
    }
    _fasServer = std::make_shared<E1FASServer>(CONSTS_MAX_ALIVE_COUNT, CONSTS_ALIVE_INTERVAL, static_cast<E1BaseServerSessionMessageListener*>(this));
    _fasServer->setHello(productIdentifier()->siteWorkerID());
    {
        B1AutoLock al(_siteInfoLock);
        _fasServer->setRegistrationList(_registrationList);
    }
    if (_fasServer->initialize(E1Consts::PORT_FAS) != true) {
        B1LOG("initialize FAS server failed: port[%d]", E1Consts::PORT_FAS);
        return false;
    }
    return true;
}

void E1FASService::implStop()
{
    if (_fasServer) {
        _fasServer->finalize();
    }
    if (_analyzer) {
        _analyzer->finalize();
    }
    E1BaseService::implStop();
}

const B1String& E1FASService::registrationListItemName()
{
    static const B1String s_name("RegistrationList");
    return s_name;
}

const B1String& E1FASService::leaderConfigItemName()
{
    static const B1String s_name("LeaderConfig");
    return s_name;
}

const B1String& E1FASService::operatorStateItemName()
{
    static const B1String s_name("OperatorState");
    return s_name;
}
