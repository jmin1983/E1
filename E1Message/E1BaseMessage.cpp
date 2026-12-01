//
// E1BaseMessage.cpp
//
// Library: E1Message
// Package: E1Message
// Module:  E1Message
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Message.h"
#include "E1BaseMessage.h"

#include <B1Base/B1Archive.h>

using namespace Ella;

E1BaseMessage::E1BaseMessage(B1String&& messageID)
    : B1Object()
    , _messageID(messageIDKey().copy(), std::move(messageID))
{
}

E1BaseMessage::~E1BaseMessage()
{
}

void E1BaseMessage::archiveTo(B1Archive* archive) const
{
    writeDataToArchive(_messageID, archive);
    B1Archive messageData;
    archiveBaseMessage(&messageData);
    archiveMessage(&messageData);
    archive->addSubArchive(messageDataKey(), messageData);
}

void E1BaseMessage::unarchiveFrom(const B1Archive& archive)
{
    if (_messageID.second.isEmpty()) {
        readDataFromArchive(archive, &_messageID);
    }
    B1Archive messageData;
    archive.getSubArchive(messageDataKey(), &messageData);
    unarchiveBaseMessage(messageData);
    unarchiveMessage(messageData);
}

B1String E1BaseMessage::toString() const
{
    return _messageID.second.copy();
}

bool E1BaseMessage::composeToJson(B1String* json) const
{
    return archiveToString(json);
}

const B1String& E1BaseMessage::messageIDKey()
{
    static const B1String s_messageIDKey("MessageID");
    return s_messageIDKey;
}

const B1String& E1BaseMessage::messageDataKey()
{
    static const B1String s_messageDataKey("MessageData");
    return s_messageDataKey;
}

E1BaseMessageReq::E1BaseMessageReq(B1String&& messageID)
    : E1BaseMessage(std::move(messageID))
{
}

E1BaseMessageReq::~E1BaseMessageReq()
{
}

E1BaseMessageRsp::E1BaseMessageRsp(B1String&& messageID)
    : E1BaseMessage(std::move(messageID))
    , _result("Result", RESULT_FAILED)
{
}

E1BaseMessageRsp::~E1BaseMessageRsp()
{
}

void E1BaseMessageRsp::archiveBaseMessage(B1Archive* messageData) const
{
    writeDataToArchive(_result, messageData);
}

void E1BaseMessageRsp::unarchiveBaseMessage(const B1Archive& messageData)
{
    readDataFromArchive(messageData, &_result);
}

B1String E1BaseMessageRsp::toString() const
{
    B1String str = E1BaseMessage::toString();
    str.appendf(", result[%d]", result());
    return str;
}

E1BaseMessageNtf::E1BaseMessageNtf(B1String&& messageID)
    : E1BaseMessage(std::move(messageID))
{
}

E1BaseMessageNtf::~E1BaseMessageNtf()
{
}
