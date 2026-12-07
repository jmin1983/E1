//
// E1BasePacketMaker.h
//
// Library: E1Network
// Package: E1Network
// Module:  E1Network
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1NETWORK_BASE_PACKET_MAKER_H
#define _E1NETWORK_BASE_PACKET_MAKER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <E1Network/E1BaseProtocol.h>

#include <vector>

namespace Ella {
    class E1BasePacketMaker {
    public:
        E1BasePacketMaker();
        virtual ~E1BasePacketMaker();
    protected:
        static void appendText(const B1String& text, std::vector<uint8>* buffer);  //  uint32 length(include end of string) + string + end of string.
        static std::vector<uint8> makeDataTextMessageReqOrRsp(uint8 type, uint32 requestNumber, const B1String& message);
    public:
        std::vector<uint8> makeDataAliveCheck();
        std::vector<uint8> makeDataHelloReq(const E1BaseProtocol::DataHelloReq& hello);
        std::vector<uint8> makeDataHelloRsp(int32 result, int32 siteWorkerID, const B1String& reason);
        std::vector<uint8> makeDataTextMessage(const B1String& message);
        std::vector<uint8> makeDataTextMessageBunch(int32 index, int32 indexCount, const B1String& message);
        std::vector<uint8> makeDataBinary(int32 index, int32 indexCount, const std::vector<uint8>& data);
        std::vector<uint8> makeDataTextMessageReq(uint32 requestNumber, const B1String& message);
        std::vector<uint8> makeDataTextMessageRsp(uint32 requestNumber, const B1String& message);
    };
}   //  !Ella

#endif  // !_E1NETWORK_BASE_PACKET_MAKER_H
