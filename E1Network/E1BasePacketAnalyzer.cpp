//
// E1BasePacketAnalyzer.cpp
//
// Library: E1Network
// Package: E1Network
// Module:  E1Network
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Network.h"
#include "E1BasePacketAnalyzer.h"
#include "E1BaseProtocol.h"

#include <B1Base/B1Endian.h>

#include <E1Base/E1Consts.h>

using namespace Ella;

E1BasePacketAnalyzer::E1BasePacketAnalyzer(size_t defaultBufferSize)
    : B1BasePacketAnalyzer(defaultBufferSize)
{
}

auto E1BasePacketAnalyzer::implAnalyzeData(const E1BaseProtocol::Header& header, uint8* data, size_t size, size_t* pos) -> ANALYZE_RESULT
{
    switch (header._type) {
        case E1BaseProtocol::Header::TYPE_ALIVE_CHECK:
            implOnProtocolTypeAliveCheck();
            break;
        case E1BaseProtocol::Header::TYPE_HELLO_REQ:
            return analyzeProtocolTypeHelloReq(data, size, pos);
        case E1BaseProtocol::Header::TYPE_HELLO_RSP:
            return analyzeProtocolTypeHelloRsp(data, size, pos);
        case E1BaseProtocol::Header::TYPE_TEXT_MESSAGE:
            return analyzeProtocolTypeTextMessage(data, size, pos);
        case E1BaseProtocol::Header::TYPE_TEXT_MESSAGE_BUNCH:
            return analyzeProtocolTypeTextMessageBunch(data, size, pos);
        case E1BaseProtocol::Header::TYPE_BINARY:
            return analyzeProtocolTypeBinary(data, size, pos);
        case E1BaseProtocol::Header::TYPE_TEXT_MESSAGE_REQ:
        case E1BaseProtocol::Header::TYPE_TEXT_MESSAGE_RSP:
            return analyzeProtocolTypeTextMessageReqOrRsp(header._type, data, size, pos);
        default:
            B1LOG("Unknown type: type[%d], size[%u], recvdBuffer_size[%u]", header._type, static_cast<uint32>(size), static_cast<uint32>(_recvdBuffer.size()));
            return ANALYZE_RESULT_FAIL;
    }
    return ANALYZE_RESULT_SUCCESS;
}

auto E1BasePacketAnalyzer::implAnalyzeData(uint8* data, size_t size, size_t* pos) -> ANALYZE_RESULT
{
    E1BaseProtocol::Header header;
    {
        const size_t headerSize = sizeof(header);
        if (size < headerSize) {
            return ANALYZE_RESULT_NOT_ENOUTH_DATA;
        }
        memcpy(&header, data, headerSize);
        (*pos) += headerSize;
    }
    return implAnalyzeData(header, data + (*pos), size - (*pos), pos);
}

auto E1BasePacketAnalyzer::analyzeText(uint8* data, size_t size, size_t* used, B1String* text) -> ANALYZE_RESULT
{
    uint32 length = 0;
    const size_t lengthSize = sizeof(length);
    if (size < lengthSize) {
        return ANALYZE_RESULT_NOT_ENOUTH_DATA;
    }
    memcpy(&length, data, lengthSize);
    length = TO_UINT32_FOR_NETWORK(length);
    if (length < 1) {
        B1LOG("invalid text length: length[%u]", length);
        return ANALYZE_RESULT_FAIL;
    }
    if (size - lengthSize < length) {   //  subtraction: no overflow on 32bit.
        return ANALYZE_RESULT_NOT_ENOUTH_DATA;
    }
    if (data[lengthSize + length - 1] != 0) {
        B1LOG("invalid text: no end of string");
        return ANALYZE_RESULT_FAIL;
    }
    try {
        text->from((char*)data + lengthSize);
    }
    catch (...) {
        B1LOG("invalid text string");
        return ANALYZE_RESULT_FAIL;
    }
    *used = lengthSize + length;
    return ANALYZE_RESULT_SUCCESS;
}

auto E1BasePacketAnalyzer::analyzeProtocolTypeHelloReq(uint8* data, size_t size, size_t* pos) -> ANALYZE_RESULT
{
    E1BaseProtocol::DataHelloReq hello;
    const size_t siteWorkerIDSize = sizeof(hello._siteWorkerID);
    const size_t buildNumSize = sizeof(hello._buildNum);
    size_t offset = siteWorkerIDSize + buildNumSize;
    if (size < offset) {
        return ANALYZE_RESULT_NOT_ENOUTH_DATA;
    }
    memcpy(&hello._siteWorkerID, data, siteWorkerIDSize);
    memcpy(&hello._buildNum, data + siteWorkerIDSize, buildNumSize);
    hello._siteWorkerID = TO_INT32_FOR_NETWORK(hello._siteWorkerID);
    hello._buildNum = TO_INT32_FOR_NETWORK(hello._buildNum);
    size_t used = 0;
    auto result = analyzeText(data + offset, size - offset, &used, &hello._workerID);
    if (result != ANALYZE_RESULT_SUCCESS) {
        return result;
    }
    offset += used;
    result = analyzeText(data + offset, size - offset, &used, &hello._protocolName);
    if (result != ANALYZE_RESULT_SUCCESS) {
        return result;
    }
    offset += used;
    implOnProtocolTypeHelloReq(std::move(hello));
    (*pos) += offset;
    return ANALYZE_RESULT_SUCCESS;
}

auto E1BasePacketAnalyzer::analyzeProtocolTypeHelloRsp(uint8* data, size_t size, size_t* pos) -> ANALYZE_RESULT
{
    E1BaseProtocol::DataHelloRsp hello;
    const size_t resultSize = sizeof(hello._result);
    const size_t siteWorkerIDSize = sizeof(hello._siteWorkerID);
    const size_t offset = resultSize + siteWorkerIDSize;
    if (size < offset) {
        return ANALYZE_RESULT_NOT_ENOUTH_DATA;
    }
    memcpy(&hello._result, data, resultSize);
    memcpy(&hello._siteWorkerID, data + resultSize, siteWorkerIDSize);
    hello._result = TO_INT32_FOR_NETWORK(hello._result);
    hello._siteWorkerID = TO_INT32_FOR_NETWORK(hello._siteWorkerID);
    size_t used = 0;
    auto result = analyzeText(data + offset, size - offset, &used, &hello._reason);
    if (result != ANALYZE_RESULT_SUCCESS) {
        return result;
    }
    implOnProtocolTypeHelloRsp(std::move(hello));
    (*pos) += offset + used;
    return ANALYZE_RESULT_SUCCESS;
}

auto E1BasePacketAnalyzer::analyzeProtocolTypeTextMessage(uint8* data, size_t size, size_t* pos) -> ANALYZE_RESULT
{
    B1String message;
    size_t used = 0;
    auto result = analyzeText(data, size, &used, &message);
    if (result != ANALYZE_RESULT_SUCCESS) {
        return result;
    }
    implOnProtocolTypeTextMessage(std::move(message));
    (*pos) += used;
    return ANALYZE_RESULT_SUCCESS;
}

auto E1BasePacketAnalyzer::analyzeProtocolTypeTextMessageBunch(uint8* data, size_t size, size_t* pos) -> ANALYZE_RESULT
{
    int32 index = E1Consts::ID_INVALID;
    int32 indexCount = 0;
    const size_t indexSize = sizeof(index);
    const size_t indexCountSize = sizeof(indexCount);
    const size_t offset = indexSize + indexCountSize;
    if (size < offset) {
        return ANALYZE_RESULT_NOT_ENOUTH_DATA;
    }
    B1String message;
    size_t used = 0;
    auto result = analyzeText(data + offset, size - offset, &used, &message);
    if (result != ANALYZE_RESULT_SUCCESS) {
        return result;
    }
    memcpy(&index, data, indexSize);
    memcpy(&indexCount, data + indexSize, indexCountSize);
    index = TO_INT32_FOR_NETWORK(index);
    indexCount = TO_INT32_FOR_NETWORK(indexCount);
    implOnProtocolTypeTextMessageBunch(index, indexCount, std::move(message));
    (*pos) += offset + used;
    return ANALYZE_RESULT_SUCCESS;
}

auto E1BasePacketAnalyzer::analyzeProtocolTypeBinary(uint8* data, size_t size, size_t* pos) -> ANALYZE_RESULT
{
    int32 index = E1Consts::ID_INVALID;
    int32 indexCount = 0;
    uint32 dataLength = 0;

    const size_t indexSize = sizeof(index);
    const size_t indexCountSize = sizeof(indexCount);
    const size_t dataLengthSize = sizeof(dataLength);
    if (size < indexSize + indexCountSize + dataLengthSize) {
        return ANALYZE_RESULT_NOT_ENOUTH_DATA;
    }

    memcpy(&dataLength, data + indexSize + indexCountSize, dataLengthSize);
    dataLength = TO_UINT32_FOR_NETWORK(dataLength);
    if (size - (indexSize + indexCountSize + dataLengthSize) < dataLength) {   //  subtraction: no overflow on 32bit.
        return ANALYZE_RESULT_NOT_ENOUTH_DATA;
    }
    memcpy(&index, data, indexSize);
    memcpy(&indexCount, data + indexSize, indexCountSize);
    index = TO_INT32_FOR_NETWORK(index);
    indexCount = TO_INT32_FOR_NETWORK(indexCount);

    implOnProtocolTypeBinary(index, indexCount, std::vector<uint8>(data + indexSize + indexCountSize + dataLengthSize, data + indexSize + indexCountSize + dataLengthSize + dataLength));
    (*pos) += (indexSize + indexCountSize + dataLengthSize + dataLength);
    return ANALYZE_RESULT_SUCCESS;
}

auto E1BasePacketAnalyzer::analyzeProtocolTypeTextMessageReqOrRsp(uint8 type, uint8* data, size_t size, size_t* pos) -> ANALYZE_RESULT
{
    uint32 requestNumber = E1BaseProtocol::REQUEST_NUMBER_NONE;
    const size_t requestNumberSize = sizeof(requestNumber);
    if (size < requestNumberSize) {
        return ANALYZE_RESULT_NOT_ENOUTH_DATA;
    }
    B1String message;
    size_t used = 0;
    auto result = analyzeText(data + requestNumberSize, size - requestNumberSize, &used, &message);
    if (result != ANALYZE_RESULT_SUCCESS) {
        return result;
    }
    memcpy(&requestNumber, data, requestNumberSize);
    requestNumber = TO_UINT32_FOR_NETWORK(requestNumber);
    if (E1BaseProtocol::Header::TYPE_TEXT_MESSAGE_REQ == type) {
        implOnProtocolTypeTextMessageReq(requestNumber, std::move(message));
    }
    else {
        implOnProtocolTypeTextMessageRsp(requestNumber, std::move(message));
    }
    (*pos) += requestNumberSize + used;
    return ANALYZE_RESULT_SUCCESS;
}
