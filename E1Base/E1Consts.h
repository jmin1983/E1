//
// E1Consts.h
//
// Library: E1Base
// Package: E1Base
// Module:  E1Base
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1BASE_CONSTS_H
#define _E1BASE_CONSTS_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <limits>

namespace Ella {
    namespace E1Consts {
        enum ID {
            ID_INVALID = -1,
        };
        //  one instance per Worker, so a service id is a fixed value (no range, no lookup).
        //  a Worker is identified by WorkerID and SiteWorkerID, not by service id.
        enum SERVICE_ID {
            SERVICE_ID_INVALID = ID_INVALID,

            SERVICE_ID_BEGIN = 1,
            SERVICE_ID_PSS = SERVICE_ID_BEGIN,  //  Process Supervisor Service.
            SERVICE_ID_MNS = 2,                 //  Monitoring Service.
            SERVICE_ID_HIS = 3,                 //  Hardware Interface Service.
            SERVICE_ID_ACS = 4,                 //  Autonomous Control Service.
            SERVICE_ID_OAS = 5,                 //  Onboard Arbitration Service.
            SERVICE_ID_FAS = 6,                 //  Fleet Arbitration Service.
            SERVICE_ID_OGS = 7,                 //  Onboard Gateway Service.
            SERVICE_ID_FGS = 8,                 //  Fleet Gateway Service.
            SERVICE_ID_OLS = 9,                 //  Onboard Lifecycle Service.
            SERVICE_ID_FLS = 10,                //  Fleet Lifecycle Service.
            SERVICE_ID_UIS = 11,                //  User Interface Service.
            SERVICE_ID_RWS = 12,                //  Record Writing Service.
            SERVICE_ID_SVS = 13,                //  Switchover Service.
            SERVICE_ID_END = 14,

            SERVICE_ID_RESERVED_BEGIN = 1001,   //  services defined by products.
        };
        //  E-base TCP ports. W1: ACS -> leader OAS, W2: standby -> active OAS, W3: OAS -> FAS, W4: OGS -> FGS, W5: OLS -> FLS.
        enum PORT {
            PORT_OAS = 41001,
            PORT_OAS_STANDBY = 41002,
            PORT_FAS = 41003,
            PORT_FGS = 41004,
            PORT_FLS = 41005,
        };
        enum RESOURCE_CAPACITY {
            RESOURCE_CAPACITY_UNKNOWN = -1, //  the resource is unknown.
            RESOURCE_CAPACITY_NO_LIMIT = 0,
        };
        inline bool isValidID(int64 id)
        {
            return id > ID_INVALID;
        }
        inline bool isFrameworkServiceID(int32 serviceID)
        {
            return SERVICE_ID_BEGIN <= serviceID && serviceID < SERVICE_ID_END;
        }
        inline const char* toServiceName(int32 serviceID)
        {
            switch (serviceID) {
                case SERVICE_ID_PSS: return "PSS";
                case SERVICE_ID_MNS: return "MNS";
                case SERVICE_ID_HIS: return "HIS";
                case SERVICE_ID_ACS: return "ACS";
                case SERVICE_ID_OAS: return "OAS";
                case SERVICE_ID_FAS: return "FAS";
                case SERVICE_ID_OGS: return "OGS";
                case SERVICE_ID_FGS: return "FGS";
                case SERVICE_ID_OLS: return "OLS";
                case SERVICE_ID_FLS: return "FLS";
                case SERVICE_ID_UIS: return "UIS";
                case SERVICE_ID_RWS: return "RWS";
                case SERVICE_ID_SVS: return "SVS";
                default:
                    break;
            }
            return "NA";
        }
        //  a version goes 1, 2, ..., max, then 1 again (0: none). true if version is baseVersion or less than half a cycle after it.
        inline bool isVersionNewerOrSame(int32 version, int32 baseVersion)
        {
            if (version <= 0) {
                return false;
            }
            if (baseVersion <= 0) {
                return true;
            }
            const int64 cycle = std::numeric_limits<int32>::max();
            const int64 distance = (static_cast<int64>(version) - baseVersion + cycle) % cycle;
            return distance < cycle / 2;
        }
    };
}   //  !Ella

#endif  // !_E1BASE_CONSTS_H
