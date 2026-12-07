//
// E1MessageAnalyzer.cpp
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
#include "E1MessageAnalyzer.h"

#include <B1Base/B1Archive.h>

using namespace Ella;

E1MessageAnalyzer::E1MessageAnalyzer()
    : _messageTable()
{
}

E1MessageAnalyzer::~E1MessageAnalyzer()
{
}

bool E1MessageAnalyzer::initialize()
{
    if (_messageTable.empty() != true) {
        return false;
    }
    if (implInitialize() != true) {
        _messageTable.clear();
        return false;
    }
    if (static_cast<int32>(_messageTable.size()) != messageCount()) {
        B1LOG("message table is not matched: table_size[%u], message_count[%d]", static_cast<uint32>(_messageTable.size()), messageCount());
        assert(false);
        _messageTable.clear();
        return false;
    }
    return true;
}

void E1MessageAnalyzer::finalize()
{
    _messageTable.clear();
}

auto E1MessageAnalyzer::analyzeMessage(const B1String& message, int32 siteWorkerID, uint32 requestNumber) const -> MESSAGE_RESULT
{
    B1Archive archive;
    if (archive.fromString(message) != true) {
        B1LOG("invalid message received: message[%s]", message.cString());
        return MESSAGE_IGNORED;
    }
    B1String messageID;
    if (archive.readData(E1BaseMessage::messageIDKey(), &messageID) != true) {
        B1LOG("no message_id received: message[%s]", message.cString());
        return MESSAGE_IGNORED;
    }
    auto itr = _messageTable.find(messageID);
    if (itr == _messageTable.end()) {
        return MESSAGE_IGNORED;
    }
    return implAnalyzeMessage(itr->second, archive, siteWorkerID, requestNumber);
}
