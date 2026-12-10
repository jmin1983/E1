//
// E1ProductIdentifier.h
//
// Library: E1Base
// Package: E1Base
// Module:  E1Base
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1BASE_PRODUCT_IDENTIFIER_H
#define _E1BASE_PRODUCT_IDENTIFIER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Base/E1Consts.h>

namespace BnD {
    class B1RedisDirectClient;
}

namespace Ella {
    //  same as D1ProductIdentifier: Site, Type, TimeZone from "System:ProductInfo" of the AS.
    //  added for E1:
    //      WorkerID: 128 bits UUID, file created by the install script (not in the AS).
    //      SiteWorkerID: "SiteWorkerID" field of "System:ProductInfo", integer given by FAS when the Worker is registered.
    //                    unique only in a site. (Site: the factory site such as YMTC or Hynix, same as Singal.)
    //      ControllerType: "ControllerType" field of "System:ProductInfo", hardware of the Worker. CONTROLLER_TYPE_UNKNOWN if none.
    //  values of SITE / TYPE are defined by products from SITE_RESERVED_BEGIN / TYPE_RESERVED_BEGIN (same as SampleSDK).
    class E1ProductIdentifier {
    public:
        E1ProductIdentifier(int32 serviceID);
        virtual ~E1ProductIdentifier();
    public:
        enum SITE {
            SITE_UNKNOWN = -1,
            SITE_RESERVED_BEGIN = 1001,
        };
        enum TYPE {
            TYPE_UNKNOWN = -1,
            TYPE_RESERVED_BEGIN = 1001,
        };
        enum CONTROLLER_TYPE {
            CONTROLLER_TYPE_UNKNOWN = -1,
            CONTROLLER_TYPE_RESERVED_BEGIN = 1001,
        };
    private:
        enum CONSTS {
            CONSTS_WORKER_ID_HEX_LENGTH = 32,   //  128 bits.
        };
    protected:
        const int32 _serviceID;
        int32 _site;
        int32 _type;
        int32 _controllerType;
        int32 _siteWorkerID;      //  E1Consts::ID_INVALID if not assigned yet.
        B1String _timeZone;
        B1String _workerID;
    private:
        static bool normalizeWorkerID(const B1String& source, B1String* result);
        static int32 toInt32(const B1String& string, int32 defaultValue);
    protected:
        virtual bool implGetProductSite(const B1String& siteString);
        virtual bool implGetProductType(const B1String& typeString);
        virtual bool implToProductSiteString(B1String* result) const { return false; }
        virtual bool implToProductTypeString(B1String* result) const { return false; }
        virtual B1String implServiceName(int32 serviceID) const { return "NA"; } //  for services defined by products.
        virtual bool implIsLeaderCandidateType(int32 type) const = 0;
        virtual bool implIsPermitHolderType(int32 type) const = 0;
    public:
        bool loadWorkerID(const B1String& filePath);
        bool getProductInfo(B1RedisDirectClient* redisReader);    //  return false if Site or Type is unknown.
        bool isRegistered() const { return E1Consts::ID_INVALID != _siteWorkerID; }
        int32 serviceID() const { return _serviceID; }
        int32 site() const { return _site; }
        int32 type() const { return _type; }
        int32 controllerType() const { return _controllerType; }
        int32 siteWorkerID() const { return _siteWorkerID; }
        const B1String& timeZone() const { return _timeZone; }
        const B1String& workerID() const { return _workerID; }
        bool isLeaderCandidateType(int32 type) const { return implIsLeaderCandidateType(type); }
        bool isPermitHolderType(int32 type) const { return implIsPermitHolderType(type); }
        B1String toProductSiteString() const;
        B1String toProductTypeString() const;
        B1String serviceName() const;
        B1String toString() const;
    public:
        static const B1String& productInfoKey();
    };
}   //  !Ella

#endif  // !_E1BASE_PRODUCT_IDENTIFIER_H
