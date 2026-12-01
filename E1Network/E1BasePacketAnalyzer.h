//
// E1BasePacketAnalyzer.h
//
// Library: E1Network
// Package: E1Network
// Module:  E1Network
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1NETWORK_BASE_PACKET_ANALYZER_H
#define _E1NETWORK_BASE_PACKET_ANALYZER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Network/B1BasePacketAnalyzer.h>
#include <E1Network/E1BaseProtocol.h>

namespace Ella {
    class E1BasePacketAnalyzer : public B1BasePacketAnalyzer {
    public:
        E1BasePacketAnalyzer(size_t defaultBufferSize = CONSTS_DEFAULT_BUFFER_RESERVED_SIZE);
    protected:
        virtual ANALYZE_RESULT implAnalyzeData(const E1BaseProtocol::Header& header, uint8* data, size_t size, size_t* pos);
        virtual void implOnProtocolTypeAliveCheck() {}
        virtual void implOnProtocolTypeHelloReq(E1BaseProtocol::DataHelloReq&& hello) {}
        virtual void implOnProtocolTypeHelloRsp(E1BaseProtocol::DataHelloRsp&& hello) {}
        virtual void implOnProtocolTypeTextMessage(B1String&& message) {}
        virtual void implOnProtocolTypeTextMessageBunch(int32 index, int32 indexCount, B1String&& message) {}
        virtual void implOnProtocolTypeBinary(int32 index, int32 indexCount, std::vector<uint8>&& binaryData) {}
        virtual void implOnProtocolTypeTextMessageReq(uint32 requestNumber, B1String&& message) {}
        virtual void implOnProtocolTypeTextMessageRsp(uint32 requestNumber, B1String&& message) {}
    protected:
        ANALYZE_RESULT implAnalyzeData(uint8* data, size_t size, size_t* pos) final;
    protected:
        ANALYZE_RESULT analyzeText(uint8* data, size_t size, size_t* used, B1String* text);   //  uint32 length(include end of string) + string.
        ANALYZE_RESULT analyzeProtocolTypeHelloReq(uint8* data, size_t size, size_t* pos);
        ANALYZE_RESULT analyzeProtocolTypeHelloRsp(uint8* data, size_t size, size_t* pos);
        ANALYZE_RESULT analyzeProtocolTypeTextMessage(uint8* data, size_t size, size_t* pos);
        ANALYZE_RESULT analyzeProtocolTypeTextMessageBunch(uint8* data, size_t size, size_t* pos);
        ANALYZE_RESULT analyzeProtocolTypeBinary(uint8* data, size_t size, size_t* pos);
        ANALYZE_RESULT analyzeProtocolTypeTextMessageReqOrRsp(uint8 type, uint8* data, size_t size, size_t* pos);
    };
}   //  !Ella

#endif  // !_E1NETWORK_BASE_PACKET_ANALYZER_H
