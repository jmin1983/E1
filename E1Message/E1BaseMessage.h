//
// E1BaseMessage.h
//
// Library: E1Message
// Package: E1Message
// Module:  E1Message
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1MESSAGE_BASE_MESSAGE_H
#define _E1MESSAGE_BASE_MESSAGE_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1DataType.h>
#include <B1Base/B1Object.h>

namespace Ella {
    //  a message inherits E1BaseMessageReq, E1BaseMessageRsp or E1BaseMessageNtf, the same as the end of its name.
    //  json: {"MessageID": ..., "MessageData": {...}}. format rules: docs/E1 10_E1 6-5.
    class E1BaseMessage : public B1Object {
    protected:
        E1BaseMessage(B1String&& messageID);
    public:
        virtual ~E1BaseMessage();
    private:
        DataString _messageID;
    private:
        virtual void archiveBaseMessage(B1Archive* messageData) const {}
        virtual void unarchiveBaseMessage(const B1Archive& messageData) {}
    protected:
        void archiveTo(B1Archive* archive) const final;
        void unarchiveFrom(const B1Archive& archive) final;
    protected:
        virtual void archiveMessage(B1Archive* messageData) const {}
        virtual void unarchiveMessage(const B1Archive& messageData) {}
    public:
        virtual B1String toString() const;
    public:
        const B1String& messageID() const { return _messageID.second; }
        bool composeToJson(B1String* json) const;
    public:
        static const B1String& messageIDKey();
        static const B1String& messageDataKey();
    };

    class E1BaseMessageReq : public E1BaseMessage {
    protected:
        E1BaseMessageReq(B1String&& messageID);
    public:
        virtual ~E1BaseMessageReq();
    private:
        void archiveBaseMessage(B1Archive* messageData) const final {}
        void unarchiveBaseMessage(const B1Archive& messageData) final {}
    };

    class E1BaseMessageRsp : public E1BaseMessage {
    protected:
        E1BaseMessageRsp(B1String&& messageID);
    public:
        virtual ~E1BaseMessageRsp();
    public:
        enum RESULT {
            RESULT_SUCCESS = 0,
            RESULT_FAILED = 1,
            RESULT_UNSUPPORTED = 2,
            RESULT_INVALID = 3,

            RESULT_RESERVED_BEGIN = 100,    //  results defined by each message.
        };
    private:
        DataInt32 _result;
    private:
        void archiveBaseMessage(B1Archive* messageData) const final;
        void unarchiveBaseMessage(const B1Archive& messageData) final;
    public:
        virtual B1String toString() const override;
    public:
        int32 result() const { return _result.second; }
        bool isSuccess() const { return RESULT_SUCCESS == _result.second; }
        void setResult(int32 result) { _result.second = result; }
    };

    class E1BaseMessageNtf : public E1BaseMessage {
    protected:
        E1BaseMessageNtf(B1String&& messageID);
    public:
        virtual ~E1BaseMessageNtf();
    private:
        void archiveBaseMessage(B1Archive* messageData) const final {}
        void unarchiveBaseMessage(const B1Archive& messageData) final {}
    };
}   //  !Ella

#endif  // !_E1MESSAGE_BASE_MESSAGE_H
