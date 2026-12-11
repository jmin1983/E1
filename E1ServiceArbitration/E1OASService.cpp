//
// E1OASService.cpp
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
#include "E1FASClient.h"
#include "E1FASService.h"
#include "E1HeldPermits.h"
#include "E1LeaderConfig.h"
#include "E1LeaderConfigMsg.h"
#include "E1LeaderPermitState.h"
#include "E1OASMsgLeaderActiveNtf.h"
#include "E1OASMsgRollCallReq.h"
#include "E1OASMsgRollCallRsp.h"
#include "E1OASMsgSiteInfoReq.h"
#include "E1OASMsgSiteInfoRsp.h"
#include "E1OASServer.h"
#include "E1OASService.h"
#include "E1OperatorState.h"
#include "E1OperatorStateMsg.h"
#include "E1Permit.h"
#include "E1ServiceArbitrationMessageAnalyzer.h"

#include <E1Base/E1Consts.h>
#include <E1Base/E1ProductIdentifier.h>
#include <E1Message/E1MessageAnalyzer.h>
#include <E1Network/E1BaseProtocol.h>
#include <E1Service/E1RegisteredWorker.h>
#include <E1Service/E1RegistrationList.h>
#include <E1Service/E1RegistrationListMsg.h>

#include <algorithm>
#include <limits>

using namespace Ella;

namespace {
    enum CONSTS {
        CONSTS_FAS_HANDLE_ID = 1,
        CONSTS_MAX_ALIVE_COUNT = 3,
        CONSTS_ALIVE_INTERVAL = 2000,
        CONSTS_REQUEST_TIMEOUT = 5000,
    };
}

E1OASService::E1OASService(std::shared_ptr<E1ProductIdentifier> productIdentifier, int32 version, B1String&& buildDate, B1String&& systemName, B1String&& serverAddress)
    : E1BaseService(productIdentifier, version, std::move(buildDate), std::move(systemName))
    , E1BaseClientSessionMessageListener()
    , E1BaseServerSessionMessageListener()
    , E1ServiceArbitrationMessageAnalyzerListener()
    , _serverAddress(std::move(serverAddress))
    , _analyzer()
    , _fasClient()
    , _oasServer()
    , _leaderLock()
    , _registrationList()
    , _leaderConfig()
    , _operatorState()
    , _active(false)
    , _ready(false)
    , _epoch(0)
    , _replicationNumber(0)
    , _permitTable()
    , _rollCall()
    , _rollCallRequests()
{
}

E1OASService::~E1OASService()
{
}

void E1OASService::requestSiteInfo()
{
    std::map<B1String, int32> items;
    {
        B1AutoLock al(_leaderLock);
        items[E1FASService::registrationListItemName().copy()] = _registrationList ? _registrationList->version() : 0;
        items[E1FASService::leaderConfigItemName().copy()] = _leaderConfig ? _leaderConfig->version() : 0;
        items[E1FASService::operatorStateItemName().copy()] = _operatorState ? _operatorState->version() : 0;
    }
    for (const auto& item : implSiteInfoItemVersions()) {
        items[item.first.copy()] = item.second;
    }
    for (const auto& item : items) {
        E1OASMsgSiteInfoReq req;
        req.setName(item.first.copy());
        req.setVersion(item.second);
        _fasClient->sendSiteInfoReq(CONSTS_FAS_HANDLE_ID, req, CONSTS_REQUEST_TIMEOUT);
    }
}

void E1OASService::checkLeader()
{
    int32 epoch = 0;
    bool epochChanged = false;
    {
        B1AutoLock al(_leaderLock);
        if (nullptr == _registrationList || nullptr == _leaderConfig) {
            return;
        }
        const bool active = _leaderConfig->activeSiteWorkerID() == productIdentifier()->siteWorkerID();
        if (active != true) {
            if (_active) {
                B1LOG("not the active leader any more: epoch[%d]", _leaderConfig->epoch());
                _active = false;
                _ready = false;
            }
            return;
        }
        if (_active) {
            if (_epoch != _leaderConfig->epoch()) {
                B1LOG("epoch changed while active: epoch[%d -> %d]", _epoch, _leaderConfig->epoch());
                _epoch = _leaderConfig->epoch();
                if (_ready) {
                    E1LeaderPermitState state;
                    state.setEpoch(_epoch);
                    state.setReplicationNumber(_replicationNumber);
                    state.writeToRedisNow(redisDirectClient());
                    epochChanged = true;
                }
            }
            if (_oasServer) {
                _oasServer->setRegistrationList(_registrationList);
            }
            if (epochChanged != true) {
                return;
            }
        }
        epoch = _leaderConfig->epoch();
    }
    if (epochChanged) {
        E1OASMsgLeaderActiveNtf ntf;
        ntf.setEpoch(epoch);
        _oasServer->sendLeaderActiveNtfToAllSessions(ntf);
        return;
    }
    startLeader(epoch);
}

void E1OASService::startLeader(int32 epoch)
{
    E1LeaderPermitState state;
    const bool hasCopy = state.readFromRedis(redisDirectClient()) && state.epoch() == epoch;
    {
        B1AutoLock al(_leaderLock);
        _active = true;
        _epoch = epoch;
        _permitTable.clear();
        _rollCall.clear();
        _rollCallRequests.clear();
        if (hasCopy) {
            _replicationNumber = state.replicationNumber();
            for (const auto& worker : _registrationList->workers()) {
                E1HeldPermits held;
                held.setWorkerID(worker.workerID().copy());
                if (held.readFromRedis(redisDirectClient()) != true) {
                    continue;
                }
                for (const auto& permit : held.permits()) {
                    _permitTable[worker.siteWorkerID()][permit.resourceID()] = permit.permitNumber();
                }
            }
            _ready = true;
        }
        else {
            _replicationNumber = 0;
            for (const auto& worker : _registrationList->workers()) {
                if (worker.isWithdrawn() != true && productIdentifier()->isPermitHolderType(worker.type())) {
                    _rollCall[worker.siteWorkerID()] = ROLL_CALL_NOT_ASKED;
                }
            }
            _ready = _rollCall.empty();
        }
        B1LOG("active leader: epoch[%d], copy[%s], roll_call_targets[%u], ready[%d]", _epoch, hasCopy ? "valid" : "none", static_cast<uint32>(_rollCall.size()), _ready ? 1 : 0);
        if (nullptr == _oasServer) {
            _oasServer = std::make_shared<E1OASServer>(CONSTS_MAX_ALIVE_COUNT, CONSTS_ALIVE_INTERVAL, static_cast<E1BaseServerSessionMessageListener*>(this));
            _oasServer->setHello(productIdentifier()->siteWorkerID());
            _oasServer->setRegistrationList(_registrationList);
            if (_oasServer->initialize(E1Consts::PORT_OAS) != true) {
                B1LOG("initialize OAS server failed: port[%d]", E1Consts::PORT_OAS);
                _oasServer.reset();
                _active = false;
                _ready = false;
                return;
            }
        }
        else {
            _oasServer->setRegistrationList(_registrationList);
        }
    }
    if (hasCopy) {
        E1LeaderPermitState newState;
        newState.setEpoch(epoch);
        newState.setReplicationNumber(state.replicationNumber());
        newState.writeToRedisNow(redisDirectClient());
    }
}

void E1OASService::processRollCall()
{
    bool becameReady = false;
    int32 epoch = 0;
    {
        B1AutoLock al(_leaderLock);
        if (_active != true || _ready || nullptr == _oasServer) {
            return;
        }
        epoch = _epoch;
        bool allAnswered = true;
        for (auto& target : _rollCall) {
            if (ROLL_CALL_ANSWERED == target.second) {
                continue;
            }
            allAnswered = false;
            if (ROLL_CALL_NOT_ASKED == target.second && _oasServer->containsSiteWorkerID(target.first)) {
                E1OASMsgRollCallReq req;
                req.setEpoch(_epoch);
                const uint32 requestNumber = _oasServer->sendRollCallReq(target.first, req, CONSTS_REQUEST_TIMEOUT);
                if (E1BaseProtocol::isValidRequestNumber(requestNumber)) {
                    target.second = ROLL_CALL_ASKED;
                    _rollCallRequests[target.first] = requestNumber;
                    B1LOG("roll call requested: site_worker_id[%d], request_number[%u]", target.first, requestNumber);
                }
            }
        }
        if (allAnswered) {
            _ready = true;
            becameReady = true;
        }
    }
    if (becameReady) {
        E1LeaderPermitState state;
        {
            B1AutoLock al(_leaderLock);
            state.setEpoch(_epoch);
            state.setReplicationNumber(_replicationNumber);
        }
        state.writeToRedisNow(redisDirectClient());
        E1OASMsgLeaderActiveNtf ntf;
        ntf.setEpoch(epoch);
        _oasServer->sendLeaderActiveNtfToAllSessions(ntf);
        B1LOG("roll call completed: permits are issued from now: epoch[%d]", epoch);
    }
}

bool E1OASService::writePermits(int32 siteWorkerID)
{
    E1HeldPermits held;
    held.setWorkerID(workerIDOf(siteWorkerID));
    auto itr = _permitTable.find(siteWorkerID);
    if (itr != _permitTable.end()) {
        for (const auto& permit : itr->second) {
            held.addPermit(E1Permit(permit.first, permit.second));
        }
    }
    E1LeaderPermitState state;
    state.setEpoch(_epoch);
    state.setReplicationNumber(_replicationNumber);
    if (held.writeToRedisNow(redisDirectClient()) != true || state.writeToRedisNow(redisDirectClient()) != true) {
        B1LOG("write permits failed: site_worker_id[%d]", siteWorkerID);
        return false;
    }
    return true;
}

B1String E1OASService::workerIDOf(int32 siteWorkerID) const
{
    for (const auto& worker : _registrationList->workers()) {
        if (worker.siteWorkerID() == siteWorkerID) {
            return worker.workerID().copy();
        }
    }
    return B1String();
}

bool E1OASService::isWithdrawn(int32 siteWorkerID) const
{
    for (const auto& worker : _registrationList->workers()) {
        if (worker.siteWorkerID() == siteWorkerID) {
            return worker.isWithdrawn();
        }
    }
    return true;
}

int32 E1OASService::heldCount(int32 resourceID, int32 exceptSiteWorkerID) const
{
    int32 count = 0;
    for (const auto& row : _permitTable) {
        if (row.first != exceptSiteWorkerID && row.second.find(resourceID) != row.second.end()) {
            ++count;
        }
    }
    return count;
}

void E1OASService::onClientSessionHelloResult(int32 handleID, int32 result, const B1String& reason)
{
    B1LOG("FAS hello result: result[%d], reason[%s]", result, reason.cString());
    if (E1BaseProtocol::HELLO_RESULT_ACCEPTED == result) {
        requestSiteInfo();
    }
}

void E1OASService::onRecvClientDataTextMessage(int32 handleID, int32 siteWorkerID, B1String&& message)
{
    if (E1MessageAnalyzer::MESSAGE_IGNORED == _analyzer->analyzeMessage(message, siteWorkerID)) {
        implOnRecvSiteInfoItem(message);
    }
}

void E1OASService::onRecvClientDataTextMessageReq(int32 handleID, int32 siteWorkerID, uint32 requestNumber, B1String&& message)
{
    _analyzer->analyzeMessage(message, siteWorkerID, requestNumber);
}

void E1OASService::onClientSessionRequestResult(int32 handleID, uint32 requestNumber, int32 result, B1String&& response)
{
    if (E1BaseProtocol::REQUEST_RESULT_SUCCESS != result) {
        B1LOG("FAS request failed: request_number[%u], result[%d]", requestNumber, result);
        return;
    }
    _analyzer->analyzeMessage(response, E1Consts::ID_INVALID, requestNumber);
}

void E1OASService::onRecvServerDataTextMessageReq(int32 siteWorkerID, uint32 requestNumber, B1String&& message)
{
    _analyzer->analyzeMessage(message, siteWorkerID, requestNumber);
}

void E1OASService::onServerSessionRequestResult(int32 siteWorkerID, uint32 requestNumber, int32 result, B1String&& response)
{
    if (E1BaseProtocol::REQUEST_RESULT_SUCCESS != result) {
        B1AutoLock al(_leaderLock);
        auto itr = _rollCallRequests.find(siteWorkerID);
        if (itr != _rollCallRequests.end() && itr->second == requestNumber) {
            B1LOG("roll call not answered: site_worker_id[%d], result[%d]: asked again", siteWorkerID, result);
            auto target = _rollCall.find(siteWorkerID);
            if (target != _rollCall.end() && ROLL_CALL_ASKED == target->second) {
                target->second = ROLL_CALL_NOT_ASKED;
            }
            _rollCallRequests.erase(itr);
        }
        return;
    }
    _analyzer->analyzeMessage(response, siteWorkerID, requestNumber);
}

bool E1OASService::onMessageE1RegistrationListMsg(const E1RegistrationListMsg& data, int32 siteWorkerID, uint32 requestNumber)
{
    const E1RegistrationList* received = data.toObject();
    if (nullptr == received) {
        return true;
    }
    auto list = std::make_shared<E1RegistrationList>();
    B1String text;
    static_cast<const B1Object*>(received)->archiveToString(&text);
    static_cast<B1Object*>(list.get())->unarchiveFromString(text);
    list->writeToRedisNow(redisDirectClient());
    B1LOG("registration list received: version[%d], workers[%u]", list->version(), static_cast<uint32>(list->workers().size()));
    {
        B1AutoLock al(_leaderLock);
        _registrationList = list;
    }
    checkLeader();
    return true;
}

bool E1OASService::onMessageE1LeaderConfigMsg(const E1LeaderConfigMsg& data, int32 siteWorkerID, uint32 requestNumber)
{
    const E1LeaderConfig* received = data.toObject();
    if (nullptr == received) {
        return true;
    }
    auto config = std::make_shared<E1LeaderConfig>();
    B1String text;
    static_cast<const B1Object*>(received)->archiveToString(&text);
    static_cast<B1Object*>(config.get())->unarchiveFromString(text);
    config->writeToRedisNow(redisDirectClient());
    B1LOG("leader config received: version[%d], epoch[%d], active_site_worker_id[%d]", config->version(), config->epoch(), config->activeSiteWorkerID());
    {
        B1AutoLock al(_leaderLock);
        _leaderConfig = config;
    }
    checkLeader();
    return true;
}

bool E1OASService::onMessageE1OperatorStateMsg(const E1OperatorStateMsg& data, int32 siteWorkerID, uint32 requestNumber)
{
    const E1OperatorState* received = data.toObject();
    if (nullptr == received) {
        return true;
    }
    auto state = std::make_shared<E1OperatorState>();
    B1String text;
    static_cast<const B1Object*>(received)->archiveToString(&text);
    static_cast<B1Object*>(state.get())->unarchiveFromString(text);
    state->writeToRedisNow(redisDirectClient());
    B1AutoLock al(_leaderLock);
    _operatorState = state;
    return true;
}

bool E1OASService::onMessageE1OASMsgSiteInfoRsp(const E1OASMsgSiteInfoRsp& data, int32 siteWorkerID, uint32 requestNumber)
{
    B1LOG("site info response: name[%s], version[%d], result[%d]", data.name().cString(), data.version(), data.result());
    return true;
}

bool E1OASService::onMessageE1OASMsgRollCallRsp(const E1OASMsgRollCallRsp& data, int32 siteWorkerID, uint32 requestNumber)
{
    B1AutoLock al(_leaderLock);
    auto itr = _rollCallRequests.find(siteWorkerID);
    if (itr == _rollCallRequests.end() || itr->second != requestNumber) {
        return true;
    }
    const int32 targetSiteWorkerID = siteWorkerID;
    _rollCallRequests.erase(itr);
    auto target = _rollCall.find(targetSiteWorkerID);
    if (target == _rollCall.end()) {
        return true;
    }
    if (data.isSuccess() != true) {
        B1LOG("roll call answer not ready: site_worker_id[%d], result[%d]: asked again", targetSiteWorkerID, data.result());
        target->second = ROLL_CALL_NOT_ASKED;
        return true;
    }
    auto& row = _permitTable[targetSiteWorkerID];
    for (int32 resourceID : data.resourceIDs()) {
        row[resourceID] = ++_replicationNumber;
    }
    writePermits(targetSiteWorkerID);
    target->second = ROLL_CALL_ANSWERED;
    B1LOG("roll call answered: site_worker_id[%d], resources[%u]", targetSiteWorkerID, static_cast<uint32>(data.resourceIDs().size()));
    return true;
}

bool E1OASService::onMessageE1ACSMsgPermitReq(const E1ACSMsgPermitReq& data, int32 siteWorkerID, uint32 requestNumber)
{
    E1ACSMsgPermitRsp rsp;
    {
        B1AutoLock al(_leaderLock);
        int32 result = E1ACSMsgPermitRsp::RESULT_SUCCESS;
        if (_active != true || data.epoch() != _epoch) {
            result = E1ACSMsgPermitRsp::RESULT_NOT_ACTIVE_LEADER;
        }
        else if (_ready != true) {
            result = E1ACSMsgPermitRsp::RESULT_NOT_READY;
        }
        else if (isWithdrawn(siteWorkerID)) {
            result = E1ACSMsgPermitRsp::RESULT_WITHDRAWN;
        }
        else if (_operatorState && _operatorState->isSiteStop()) {
            result = E1ACSMsgPermitRsp::RESULT_SITE_STOP;
        }
        else {
            const auto& row = _permitTable[siteWorkerID];
            for (int32 resourceID : data.resourceIDs()) {
                if (row.find(resourceID) != row.end()) {
                    continue;
                }
                const int32 capacity = implResourceCapacity(resourceID);
                if (capacity < 0) {
                    result = E1ACSMsgPermitRsp::RESULT_UNKNOWN_RESOURCE;
                    break;
                }
                if (_operatorState) {
                    const auto& noEntry = _operatorState->noEntryResourceIDs();
                    if (std::find(noEntry.begin(), noEntry.end(), resourceID) != noEntry.end()) {
                        result = E1ACSMsgPermitRsp::RESULT_NO_ENTRY;
                        break;
                    }
                }
                if (capacity > 0 && heldCount(resourceID, siteWorkerID) >= capacity) {
                    result = E1ACSMsgPermitRsp::RESULT_OCCUPIED;
                    break;
                }
            }
        }
        if (E1ACSMsgPermitRsp::RESULT_SUCCESS == result) {
            auto& row = _permitTable[siteWorkerID];
            bool changed = false;
            for (int32 resourceID : data.resourceIDs()) {
                if (row.find(resourceID) == row.end()) {
                    row[resourceID] = ++_replicationNumber;
                    changed = true;
                }
                rsp.addPermit(E1Permit(resourceID, row[resourceID]));
            }
            if (changed && writePermits(siteWorkerID) != true) {
                for (int32 resourceID : data.resourceIDs()) {
                    row.erase(resourceID);
                }
                result = E1ACSMsgPermitRsp::RESULT_FAILED;
                E1ACSMsgPermitRsp failed;
                failed.setResult(result);
                _oasServer->sendPermitRsp(siteWorkerID, requestNumber, failed);
                return true;
            }
        }
        rsp.setResult(result);
    }
    B1LOG("permit: site_worker_id[%d], %s -> %s", siteWorkerID, data.toString().cString(), rsp.toString().cString());
    _oasServer->sendPermitRsp(siteWorkerID, requestNumber, rsp);
    return true;
}

bool E1OASService::onMessageE1ACSMsgPermitReturnReq(const E1ACSMsgPermitReturnReq& data, int32 siteWorkerID, uint32 requestNumber)
{
    E1ACSMsgPermitReturnRsp rsp;
    {
        B1AutoLock al(_leaderLock);
        if (_active != true || data.epoch() != _epoch) {
            rsp.setResult(E1ACSMsgPermitReturnRsp::RESULT_NOT_ACTIVE_LEADER);
        }
        else {
            auto& row = _permitTable[siteWorkerID];
            bool changed = false;
            for (const auto& permit : data.permits()) {
                auto itr = row.find(permit.resourceID());
                if (itr != row.end() && itr->second == permit.permitNumber()) {
                    row.erase(itr);
                    changed = true;
                }
            }
            if (changed) {
                writePermits(siteWorkerID);
            }
            rsp.setResult(E1ACSMsgPermitReturnRsp::RESULT_SUCCESS);
        }
    }
    B1LOG("permit return: site_worker_id[%d], %s -> result[%d]", siteWorkerID, data.toString().cString(), rsp.result());
    _oasServer->sendPermitReturnRsp(siteWorkerID, requestNumber, rsp);
    return true;
}

bool E1OASService::onMessageE1ACSMsgHeldPermitsReq(const E1ACSMsgHeldPermitsReq& data, int32 siteWorkerID, uint32 requestNumber)
{
    E1ACSMsgHeldPermitsRsp rsp;
    {
        B1AutoLock al(_leaderLock);
        if (_active != true || data.epoch() != _epoch) {
            rsp.setResult(E1ACSMsgHeldPermitsRsp::RESULT_NOT_ACTIVE_LEADER);
        }
        else {
            auto itr = _permitTable.find(siteWorkerID);
            if (itr != _permitTable.end()) {
                for (const auto& permit : itr->second) {
                    rsp.addPermit(E1Permit(permit.first, permit.second));
                }
            }
            rsp.setResult(E1ACSMsgHeldPermitsRsp::RESULT_SUCCESS);
        }
    }
    _oasServer->sendHeldPermitsRsp(siteWorkerID, requestNumber, rsp);
    return true;
}

bool E1OASService::implStart()
{
    if (E1BaseService::implStart() != true) {
        return false;
    }
    _analyzer = std::make_shared<E1ServiceArbitrationMessageAnalyzer>(static_cast<E1ServiceArbitrationMessageAnalyzerListener*>(this));
    if (_analyzer->initialize() != true) {
        B1LOG("initialize analyzer failed");
        return false;
    }
    {
        auto list = std::make_shared<E1RegistrationList>();
        auto config = std::make_shared<E1LeaderConfig>();
        auto state = std::make_shared<E1OperatorState>();
        B1AutoLock al(_leaderLock);
        if (list->readFromRedis(redisDirectClient())) {
            _registrationList = list;
        }
        if (config->readFromRedis(redisDirectClient())) {
            _leaderConfig = config;
        }
        if (state->readFromRedis(redisDirectClient())) {
            _operatorState = state;
        }
    }
    _fasClient = std::make_shared<E1FASClient>(CONSTS_MAX_ALIVE_COUNT, CONSTS_ALIVE_INTERVAL, static_cast<E1BaseClientSessionMessageListener*>(this));
    _fasClient->setHello(productIdentifier()->siteWorkerID(), productIdentifier()->workerID().copy(), version());
    if (_fasClient->initialize() != true) {
        B1LOG("initialize FAS client failed");
        return false;
    }
    if (_fasClient->connect(_serverAddress, E1Consts::PORT_FAS, CONSTS_FAS_HANDLE_ID) != true) {
        B1LOG("connect FAS failed: address[%s], port[%d]: retried by the client", _serverAddress.cString(), E1Consts::PORT_FAS);
    }
    checkLeader();
    return true;
}

bool E1OASService::implWorking()
{
    processRollCall();
    return E1BaseService::implWorking();
}

void E1OASService::implStop()
{
    if (_fasClient) {
        _fasClient->finalize();
    }
    if (_oasServer) {
        _oasServer->finalize();
    }
    if (_analyzer) {
        _analyzer->finalize();
    }
    E1BaseService::implStop();
}

bool E1OASService::isActiveLeader() const
{
    B1AutoLock al(_leaderLock);
    return _active;
}

bool E1OASService::isLeaderReady() const
{
    B1AutoLock al(_leaderLock);
    return _ready;
}
