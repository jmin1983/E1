//
// E1BasePacketMaker.cpp
//
// Library: E1Network
// Package: E1Network
// Module:  E1Network
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Network.h"
#include "E1BasePacketMaker.h"

#include <B1Base/B1Endian.h>

using namespace Ella;

E1BasePacketMaker::E1BasePacketMaker()
{
}

E1BasePacketMaker::~E1BasePacketMaker()
{
}

void E1BasePacketMaker::appendText(const B1String& text, std::vector<uint8>* buffer)
{
    uint32 dataLength = TO_UINT32_FOR_NETWORK(static_cast<uint32>(text.length() + 1));  //  include end of string.
    buffer->insert(buffer->end(), (uint8*)&dataLength, (uint8*)&dataLength + sizeof(dataLength));
    buffer->insert(buffer->end(), text.cString(), text.cString() + text.length());
    buffer->push_back(0);   //  include end of string;
}

auto E1BasePacketMaker::makeDataAliveCheck() -> std::vector<uint8>
{
    E1BaseProtocol::Header header(E1BaseProtocol::Header::TYPE_ALIVE_CHECK);
    return std::vector<uint8>((uint8*)&header, (uint8*)&header + sizeof(header));
}

auto E1BasePacketMaker::makeDataHelloReq(const E1BaseProtocol::DataHelloReq& hello) -> std::vector<uint8>
{
    E1BaseProtocol::Header header(E1BaseProtocol::Header::TYPE_HELLO_REQ);
    int32 dataSiteWorkerID = TO_INT32_FOR_NETWORK(hello._siteWorkerID);
    int32 dataBuildNum = TO_INT32_FOR_NETWORK(hello._buildNum);
    std::vector<uint8> buffer;
    buffer.reserve(sizeof(header) + sizeof(dataSiteWorkerID) + sizeof(dataBuildNum) + sizeof(uint32) * 2 + hello._workerID.length() + hello._protocolName.length() + 2);
    buffer.insert(buffer.end(), (uint8*)&header, (uint8*)&header + sizeof(header));
    buffer.insert(buffer.end(), (uint8*)&dataSiteWorkerID, (uint8*)&dataSiteWorkerID + sizeof(dataSiteWorkerID));
    buffer.insert(buffer.end(), (uint8*)&dataBuildNum, (uint8*)&dataBuildNum + sizeof(dataBuildNum));
    appendText(hello._workerID, &buffer);
    appendText(hello._protocolName, &buffer);
    return buffer;
}

auto E1BasePacketMaker::makeDataHelloRsp(int32 result, int32 siteWorkerID, const B1String& reason) -> std::vector<uint8>
{
    E1BaseProtocol::Header header(E1BaseProtocol::Header::TYPE_HELLO_RSP);
    int32 dataResult = TO_INT32_FOR_NETWORK(result);
    int32 dataSiteWorkerID = TO_INT32_FOR_NETWORK(siteWorkerID);
    std::vector<uint8> buffer;
    buffer.reserve(sizeof(header) + sizeof(dataResult) + sizeof(dataSiteWorkerID) + sizeof(uint32) + reason.length() + 1);
    buffer.insert(buffer.end(), (uint8*)&header, (uint8*)&header + sizeof(header));
    buffer.insert(buffer.end(), (uint8*)&dataResult, (uint8*)&dataResult + sizeof(dataResult));
    buffer.insert(buffer.end(), (uint8*)&dataSiteWorkerID, (uint8*)&dataSiteWorkerID + sizeof(dataSiteWorkerID));
    appendText(reason, &buffer);
    return buffer;
}

auto E1BasePacketMaker::makeDataTextMessage(const B1String& message) -> std::vector<uint8>
{
    E1BaseProtocol::Header header(E1BaseProtocol::Header::TYPE_TEXT_MESSAGE);
    std::vector<uint8> buffer;
    buffer.reserve(sizeof(header) + sizeof(uint32) + message.length() + 1);
    buffer.insert(buffer.end(), (uint8*)&header, (uint8*)&header + sizeof(header));
    appendText(message, &buffer);
    return buffer;
}

auto E1BasePacketMaker::makeDataTextMessageBunch(int32 index, int32 indexCount, const B1String& message) -> std::vector<uint8>
{
    E1BaseProtocol::Header header(E1BaseProtocol::Header::TYPE_TEXT_MESSAGE_BUNCH);
    int32 dataIndex = TO_INT32_FOR_NETWORK(index);
    int32 dataIndexCount = TO_INT32_FOR_NETWORK(indexCount);
    std::vector<uint8> buffer;
    buffer.reserve(sizeof(header) + sizeof(dataIndex) + sizeof(dataIndexCount) + sizeof(uint32) + message.length() + 1);
    buffer.insert(buffer.end(), (uint8*)&header, (uint8*)&header + sizeof(header));
    buffer.insert(buffer.end(), (uint8*)&dataIndex, (uint8*)&dataIndex + sizeof(dataIndex));
    buffer.insert(buffer.end(), (uint8*)&dataIndexCount, (uint8*)&dataIndexCount + sizeof(dataIndexCount));
    appendText(message, &buffer);
    return buffer;
}

auto E1BasePacketMaker::makeDataBinary(int32 index, int32 indexCount, const std::vector<uint8>& data) -> std::vector<uint8>
{
    E1BaseProtocol::Header header(E1BaseProtocol::Header::TYPE_BINARY);
    int32 dataIndex = TO_INT32_FOR_NETWORK(index);
    int32 dataIndexCount = TO_INT32_FOR_NETWORK(indexCount);
    uint32 dataLength = TO_UINT32_FOR_NETWORK(static_cast<uint32>(data.size()));
    std::vector<uint8> buffer;
    buffer.reserve(sizeof(header) + sizeof(dataIndex) + sizeof(dataIndexCount) + sizeof(dataLength) + data.size());
    buffer.insert(buffer.end(), (uint8*)&header, (uint8*)&header + sizeof(header));
    buffer.insert(buffer.end(), (uint8*)&dataIndex, (uint8*)&dataIndex + sizeof(dataIndex));
    buffer.insert(buffer.end(), (uint8*)&dataIndexCount, (uint8*)&dataIndexCount + sizeof(dataIndexCount));
    buffer.insert(buffer.end(), (uint8*)&dataLength, (uint8*)&dataLength + sizeof(dataLength));
    buffer.insert(buffer.end(), data.begin(), data.end());
    return buffer;
}

auto E1BasePacketMaker::makeDataTextMessageReqOrRsp(uint8 type, uint32 requestNumber, const B1String& message) -> std::vector<uint8>
{
    E1BaseProtocol::Header header(type);
    uint32 dataRequestNumber = TO_UINT32_FOR_NETWORK(requestNumber);
    std::vector<uint8> buffer;
    buffer.reserve(sizeof(header) + sizeof(dataRequestNumber) + sizeof(uint32) + message.length() + 1);
    buffer.insert(buffer.end(), (uint8*)&header, (uint8*)&header + sizeof(header));
    buffer.insert(buffer.end(), (uint8*)&dataRequestNumber, (uint8*)&dataRequestNumber + sizeof(dataRequestNumber));
    appendText(message, &buffer);
    return buffer;
}

auto E1BasePacketMaker::makeDataTextMessageReq(uint32 requestNumber, const B1String& message) -> std::vector<uint8>
{
    return makeDataTextMessageReqOrRsp(E1BaseProtocol::Header::TYPE_TEXT_MESSAGE_REQ, requestNumber, message);
}

auto E1BasePacketMaker::makeDataTextMessageRsp(uint32 requestNumber, const B1String& message) -> std::vector<uint8>
{
    return makeDataTextMessageReqOrRsp(E1BaseProtocol::Header::TYPE_TEXT_MESSAGE_RSP, requestNumber, message);
}
