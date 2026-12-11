//
// E1BaseProtocol.h
//
// Library: E1Network
// Package: E1Network
// Module:  E1Network
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1NETWORK_BASE_PROTOCOL_H
#define _E1NETWORK_BASE_PROTOCOL_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Base/E1Consts.h>

namespace Ella {
    //  E-base peer protocol: same framing as D1BaseProtocol.
    //  difference: TYPE_NOTIFY_ID (one way int32) is replaced by Hello (request and response).
    namespace E1BaseProtocol {
        enum CONSTS {
            CONSTS_CLIENT_RECONNECT_INTERVAL_MIN = 500,
            CONSTS_CLIENT_RECONNECT_INTERVAL_MAX = 4000,
            CONSTS_HELLO_TIMEOUT_ALIVE_COUNT_TIMES = 10,    //  server disconnects if no Hello request in (maxAliveCount * this) alive intervals. (same as D1 NOTIFY_ID)
        };
        struct Header {
            enum TYPE {
                TYPE_UNKNOWN = 0,
                TYPE_ALIVE_CHECK = 1,
                TYPE_HELLO_REQ = 2,    //  client -> server, right after connected.
                TYPE_TEXT_MESSAGE = 3,
                TYPE_TEXT_MESSAGE_BUNCH = 4,
                TYPE_BINARY = 5,
                TYPE_HELLO_RSP = 6,    //  server -> client.
                TYPE_TEXT_MESSAGE_REQ = 7,
                TYPE_TEXT_MESSAGE_RSP = 8,

                TYPE_BEGIN_USER = 100,

                TYPE_MAX = 254,
                TYPE_RESERVED = 255,
            };
            enum VERSION_MAJOR {
                VERSION_MAJOR_1 = 1,

                VERSION_MAJOR_LATEST = VERSION_MAJOR_1,
            };
            enum VERSION_MINOR {
                VERSION_MINOR_1 = 0,

                VERSION_MINOR_LATEST = VERSION_MINOR_1,
            };
            enum VERSION_PATCH {
                VERSION_PATCH_1 = 0,

                VERSION_PATCH_LATEST = VERSION_PATCH_1,
            };
            Header(uint8 type = TYPE_UNKNOWN) : _major(VERSION_MAJOR_LATEST), _minor(VERSION_MINOR_LATEST), _patch(VERSION_PATCH_LATEST), _type(type) {}
            uint8 _major;
            uint8 _minor;
            uint8 _patch;
            uint8 _type;
        };
        struct DataTextMessage {
            DataTextMessage() : _length(0) {}
            uint32 _length; //  include end of string.
            B1String _message;
        };
        enum HELLO_RESULT {
            HELLO_RESULT_NOT_CHECKED = -1,
            HELLO_RESULT_ACCEPTED = 0,
            HELLO_RESULT_PROTOCOL_MISMATCH = 1,     //  connected to a wrong protocol(port).
            HELLO_RESULT_NOT_REGISTERED = 2,        //  unknown WorkerID.
            HELLO_RESULT_REGISTRATION_MISMATCH = 3, //  SiteWorkerID, WorkerID or IP is different from the registration list.
            HELLO_RESULT_SITE_WORKER_ID_IN_USE = 4, //  another session of the same SiteWorkerID is still connected.

            HELLO_RESULT_RESERVED_BEGIN = 100,      //  results defined by services.
        };
        //  Hello request: data = int32 SiteWorkerID, int32 BuildNum, text WorkerID, text protocol name.
        //  BuildNum is not compared(log only). WorkerID is sent only in Hello, not in other messages.
        struct DataHelloReq {
            DataHelloReq() : _siteWorkerID(E1Consts::ID_INVALID), _buildNum(0) {}
            int32 _siteWorkerID;    //  E1Consts::ID_INVALID if not registered yet(AS has no SiteWorkerID).
            int32 _buildNum;
            B1String _workerID;
            B1String _protocolName;
        };
        //  Hello response: data = int32 result(HELLO_RESULT), int32 SiteWorkerID of the responding server, text reason.
        //  connection is not closed even if not accepted. application messages are not processed until accepted.
        struct DataHelloRsp {
            DataHelloRsp() : _result(HELLO_RESULT_NOT_CHECKED), _siteWorkerID(E1Consts::ID_INVALID) {}
            int32 _result;
            int32 _siteWorkerID;
            B1String _reason;
        };
        //  request and response: data = uint32 request number, text message. the response returns the request number of the request.
        enum REQUEST_NUMBER {
            REQUEST_NUMBER_NONE = 0,    //  not a request, or not sent.
        };
        inline bool isValidRequestNumber(uint32 requestNumber)
        {
            return requestNumber > REQUEST_NUMBER_NONE;
        }
        enum REQUEST_RESULT {
            REQUEST_RESULT_SUCCESS = 0,
            REQUEST_RESULT_TIMEOUT,
            REQUEST_RESULT_DISCONNECTED,
        };
    };
}   //  !Ella

#endif  // !_E1NETWORK_BASE_PROTOCOL_H
