//
// E1MessageAnalyzer.h
//
// Library: E1Message
// Package: E1Message
// Module:  E1Message
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1MESSAGE_MESSAGE_ANALYZER_H
#define _E1MESSAGE_MESSAGE_ANALYZER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <unordered_map>

namespace BnD {
    class B1Archive;
}

namespace Ella {
    //  base of the message analyzer of each module: finds the message by MessageID.
    //  the module analyzer has its message list (enum MSG, table, switch) and listener, same as D1MessageAnalyzer.
    class E1MessageAnalyzer {
    public:
        E1MessageAnalyzer();
        virtual ~E1MessageAnalyzer();
    public:
        enum MESSAGE_RESULT {
            MESSAGE_COMPLETE = 0,   //  message process completed.
            MESSAGE_INCOMPLETE,     //  message can not be processed for this time.
            MESSAGE_IGNORED,        //  message can not be handled in this analyzer.
        };
    protected:
        std::unordered_map<B1String, int32> _messageTable;  //  map<message_id, MSG>
    protected:
        virtual int32 messageCount() const = 0;
        virtual bool implInitialize() = 0;
        virtual MESSAGE_RESULT implAnalyzeMessage(int32 message, const B1Archive& archive, int32 siteWorkerID, uint32 requestNumber) const = 0;
    public:
        bool initialize();
        void finalize();
        //  siteWorkerID: SiteWorkerID of the Worker on the other end of the E-base connection the message came in on. E1Consts::ID_INVALID if not received on an E-base connection (ex. local AS).
        //  requestNumber: 0 if not a Req.
        MESSAGE_RESULT analyzeMessage(const B1String& message, int32 siteWorkerID, uint32 requestNumber = 0) const;
    };
}   //  !Ella

#endif  // !_E1MESSAGE_MESSAGE_ANALYZER_H
