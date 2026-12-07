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
            SERVICE_ID_MNS,                     //  Monitoring Service.
            SERVICE_ID_HIS,                     //  Hardware Interface Service.
            SERVICE_ID_ACS,                     //  Autonomous Control Service.
            SERVICE_ID_OAS,                     //  Onboard Arbitration Service.
            SERVICE_ID_FAS,                     //  Fleet Arbitration Service.
            SERVICE_ID_OGS,                     //  Onboard Gateway Service.
            SERVICE_ID_FGS,                     //  Fleet Gateway Service.
            SERVICE_ID_OLS,                     //  Onboard Lifecycle Service.
            SERVICE_ID_FLS,                     //  Fleet Lifecycle Service.
            SERVICE_ID_UIS,                     //  User Interface Service.
            SERVICE_ID_RWS,                     //  Record Writing Service.
            SERVICE_ID_SVS,                     //  Switchover Service.
            SERVICE_ID_END,

            SERVICE_ID_RESERVED_BEGIN = 1001,   //  services defined by products.
        };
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
