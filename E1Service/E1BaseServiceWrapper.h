//
// E1BaseServiceWrapper.h
//
// Library: E1Service
// Package: E1Service
// Module:  E1Service
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICE_BASE_SERVICE_WRAPPER_H
#define _E1SERVICE_BASE_SERVICE_WRAPPER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1Condition.h>
#include <B1Base/B1FileLog.h>
#include <B1Base/B1Singleton.h>
#include <B1Base/B1SystemUtil.h>
#include <B1Base/B1Time.h>
#include <B1Redic/B1RedisDirectClient.h>

#include <E1Base/E1ConfFileReader.h>
#include <E1Base/E1Consts.h>
#include <E1Base/E1ProductIdentifier.h>

namespace Ella {
    //  same order as D1BaseServiceWrapper: AS -> product info -> file log -> main service.
    //  differences: service id is a fixed value given by the service (no lookup), no redis time sync (PSS changes OS clock),
    //               WorkerID file is read, and a service may wait until the Worker is registered (SiteWorkerID exists).
    template <typename T, typename U>
    class E1BaseServiceWrapper : public B1Singleton<U> {
    public:
        E1BaseServiceWrapper() {}
        virtual ~E1BaseServiceWrapper() { deinitFileLog(); }
    private:
        enum CONSTS {
            CONSTS_ADMIN_DB = 0,
            CONSTS_REGISTRATION_CHECK_INTERVAL = 1000,
            CONSTS_REGISTRATION_WAITING_LOG_INTERVAL = 60,  //  counts of check interval.
        };
    protected:
        std::shared_ptr<T> _service;
        std::shared_ptr<B1FileLog> _fileLog;
        B1Condition _stopCondition;
    protected:
        static void writeErrorFile(const char* fileNamePrefix, const B1String& errorMessage)
        {
            printf("%s\n", errorMessage.cString());
            if (FILE* fp = fopen((B1SystemUtil::getCurrentDirectory() + "/" + fileNamePrefix + "." + B1SystemUtil::getFileNameOnly()).cString(), "w")) {
                fwrite(errorMessage.cString(), sizeof(char), errorMessage.length(), fp);
                fclose(fp);
            }
        }
        static const B1String& adminAddress()
        {
            static const B1String s_adminAddress("127.0.0.1"); //  AS of this Worker only.
            return s_adminAddress;
        }
        bool initFileLog(int32 serviceID, B1String&& logFilePath, B1String&& fileName, int32 logCounts)
        {
            if (_fileLog != nullptr) {
                return false;
            }
            _fileLog = std::make_shared<B1FileLog>();
            if (_fileLog->start(std::move(logFilePath), std::move(fileName), logCounts) != true) {
                _fileLog.reset();
                return false;
            }
            setLogger(_fileLog.get(), serviceID);
            return true;
        }
        void deinitFileLog()
        {
            if (_fileLog) {
                setLogger(nullptr, 0);
                _fileLog->stop();
                _fileLog.reset();
            }
        }
        bool waitRegistration(E1ProductIdentifier* productIdentifier, B1RedisDirectClient* redisReader)
        {
            int32 checkCount = 0;
            while (true) {
                productIdentifier->getProductInfo(redisReader);
                if (productIdentifier->isRegistered()) {
                    return true;
                }
                if (0 == checkCount++ % CONSTS_REGISTRATION_WAITING_LOG_INTERVAL) {
                    B1LOG("waiting for Worker registration: worker_id[%s]", productIdentifier->workerID().cString());
                }
                if (_stopCondition.wait(CONSTS_REGISTRATION_CHECK_INTERVAL)) {
                    B1LOG("stop requested while waiting for Worker registration");
                    return false;
                }
            }
        }
    protected:
        virtual std::shared_ptr<T> createMainService(std::shared_ptr<E1ProductIdentifier> productIdentifier) = 0;
        virtual int32 serviceID() const = 0;
        virtual E1ProductIdentifier* createProductIdentifier(int32 serviceID) = 0;
        virtual bool requireRegisteredWorker() const { return false; }  //  true: start after the Worker is registered (SiteWorkerID exists).
        virtual void onMainServiceStartBefore() {}
    public:
        bool start(const E1ConfFileReader& config, const B1String& startingLog, bool ignoreFileLogFailure = false)
        {
            if (_service) {
                printf("already started");
                assert(false);
                return false;
            }
            {
                const uint16 adminPort = static_cast<uint16>(config.adminPort());
                B1RedisDirectClient client(nullptr);
                if (client.initializeReadOnly(adminAddress(), adminPort, CONSTS_ADMIN_DB) != true) {
                    writeErrorFile("can_not_connect_to_server", B1String::formatAs("unable to connect Administration Service: address[%s], port[%d], db[%d]",
                        adminAddress().cString(), adminPort, CONSTS_ADMIN_DB));
                    assert(false);
                    return false;
                }
                const int32 id = serviceID();
                std::shared_ptr<E1ProductIdentifier> productIdentifier(createProductIdentifier(id));
                if (productIdentifier == nullptr) {
                    printf("create product identifier failed");
                    client.finalize();
                    assert(false);
                    return false;
                }
                const B1String workerIDFilePath = config.workerIDFilePath();
                if (productIdentifier->loadWorkerID(workerIDFilePath) != true) {
                    writeErrorFile("can_not_read_worker_id", B1String::formatAs("unable to read WorkerID file[%s]", workerIDFilePath.cString()));
                    client.finalize();
                    assert(false);
                    return false;
                }
                const B1String serviceName = productIdentifier->serviceName();
                const B1String logFilePath = config.logPath() + "/" + serviceName;
                B1String logFileName(serviceName.copy());
                logFileName.makeLower();
                if (initFileLog(id, logFilePath.copy(), logFileName.copy(), config.logCounts()) != true) {
                    if (ignoreFileLogFailure != true) {
                        writeErrorFile("can_not_create_log", B1String::formatAs("unable to start log file[%s/%s]", logFilePath.cString(), logFileName.cString()));
                        client.finalize();
                        assert(false);
                        return false;
                    }
                }
                B1LOG("initializing service: name[%s] %s", serviceName.cString(), startingLog.cString());
                if (requireRegisteredWorker()) {
                    if (waitRegistration(productIdentifier.get(), &client) != true) {
                        client.finalize();
                        return false;
                    }
                }
                else {
                    productIdentifier->getProductInfo(&client);
                }
                B1Time::setCurrentTimeZone(productIdentifier->timeZone());
                B1LOG("time_zone[%s], %s", productIdentifier->timeZone().cString(), productIdentifier->toString().cString());
                client.finalize();
                _service = createMainService(productIdentifier);
            }
            if (_service == nullptr) {
                printf("create main service failed");
                assert(false);
                return false;
            }

            B1LOG("starting %s", _service->toString().cString());
            onMainServiceStartBefore();
            if (_service->start() != true) {
                b1log("start failed %s", _service->toString().cString());
                _service->stop();
                return false;
            }
            B1LOG("%s started", _service->toString().cString());
            return true;
        }
        void wait()
        {
            if (_service) {
                _service->wait();
                B1LOG("%s stopped", _service->toString().cString());
            }
        }
        void stop()
        {
            _stopCondition.signal();
            if (_service) {
                _service->stop();
            }
        }
        bool isStopped() const
        {
            return _service ? _service->isStopped() : false;
        }
        B1String serviceName()
        {
            return _service ? _service->mainServiceName().copy() : "unknown";
        }
    };
}   //  !Ella

#endif  // !_E1SERVICE_BASE_SERVICE_WRAPPER_H
