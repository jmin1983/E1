//
// E1RegisteredWorker.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_REGISTERED_WORKER_H
#define _E1SERVICEARBITRATION_REGISTERED_WORKER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1DataType.h>
#include <B1Base/B1Object.h>

namespace Ella {
    class E1RegisteredWorker : public B1Object {
    public:
        E1RegisteredWorker();
        E1RegisteredWorker(E1RegisteredWorker&& r) noexcept;
        virtual ~E1RegisteredWorker();
    protected:
        DataInt32 _siteWorkerID;
        DataString _workerID;
        DataString _ip;
        DataInt32 _type;            //  what the Worker does (OHT, fixed Worker, ...). same value as "Type" of System:ProductInfo.
        DataInt32 _controllerType;  //  hardware of the Worker (EMUL, ...), selects the Motion implementation. same value as "ControllerType" of System:ProductInfo.
        DataBool _withdrawn;
    protected:
        void archiveTo(B1Archive* archive) const final;
        void unarchiveFrom(const B1Archive& archive) final;
    public:
        int32 siteWorkerID() const { return _siteWorkerID.second; }
        const B1String& workerID() const { return _workerID.second; }
        const B1String& ip() const { return _ip.second; }
        int32 type() const { return _type.second; }
        int32 controllerType() const { return _controllerType.second; }
        bool isWithdrawn() const { return _withdrawn.second; }

        void setSiteWorkerID(int32 value) { _siteWorkerID.second = value; }
        void setWorkerID(B1String&& value) { _workerID.second = std::move(value); }
        void setIP(B1String&& value) { _ip.second = std::move(value); }
        void setType(int32 value) { _type.second = value; }
        void setControllerType(int32 value) { _controllerType.second = value; }
        void setWithdrawn(bool value) { _withdrawn.second = value; }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_REGISTERED_WORKER_H
