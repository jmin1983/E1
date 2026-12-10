//
// E1ConfFileReader.h
//
// Library: E1Base
// Package: E1Base
// Module:  E1Base
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1BASE_CONF_FILE_READER_H
#define _E1BASE_CONF_FILE_READER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1DataType.h>

namespace Ella {
    class E1JSONReadWriter;
    //  site-common config.json: every Worker of a site uses the same file.
    //  LogPath, LogDays: same as D1ConfFileReader.
    //  AdminPort: port of the AS of this Worker. (address is always 127.0.0.1 and db is always 0, so they are not here.)
    //  ServerAddress: Floating IP of the server, used by Worker to server connections.
    //  D1RawFileReader + D1ConfFileReader in one class. JSON is read and written by E1JSONReadWriter (kept apart so that boost is not in this header).
    //  a service may inherit this to add fields or to read/write another JSON file (same as Singal DCS/SMS/EmulConveyorConfFile).
    class E1ConfFileReader {
    public:
        E1ConfFileReader();
        virtual ~E1ConfFileReader();
    private:
        std::shared_ptr<E1JSONReadWriter> _jsonReadWriter;
        B1String _configDirectory;
    protected:
        DataString _logPath;
        DataString _serverAddress;
        DataInt32 _logDays;
        DataInt32 _adminPort;
    protected:
        virtual B1String implConfigFilePath() const;
        virtual B1String defaultLogPath() const;
        virtual B1String implWorkerIDFilePath() const;
        virtual int32 defaultLogDays() const;
        virtual B1String implToString() const;
        virtual bool implLoad(const B1String& filePath);
        virtual bool implSave(const B1String& filePath);
        virtual bool validate() const;
        virtual bool readData();
        virtual bool writeData();
    protected:
        bool readJSON(const B1String& filePath);
        bool writeJSON(const B1String& filePath);
        bool getBool(const B1String& path, bool* value) const;
        bool getInt32(const B1String& path, int32* value) const;
        bool getString(const B1String& path, B1String* value) const;
        bool getData(DataBool* data) const;
        bool getData(DataInt32* data) const;
        bool getData(DataString* data) const;
        bool putBool(const B1String& path, bool value);
        bool putInt32(const B1String& path, int32 value);
        bool putString(const B1String& path, const B1String& value);
        bool putData(const DataBool& data);
        bool putData(const DataInt32& data);
        bool putData(const DataString& data);
    public:
        B1String toString() const;
        bool load(const B1String& filePath);
        bool save(const B1String& filePath);
        B1String configFilePath() const;
        bool loadDefault();
        bool saveDefault();
        B1String workerIDFilePath() const;  //  WorkerID file: <config directory>/worker_id
        const B1String& serverAddress() const { return _serverAddress.second; }
        B1String logPath() const;
        int32 logCounts() const;
        int32 logDays() const { return _logDays.second; }
        int32 adminPort() const { return _adminPort.second; }

        void setConfigDirectory(B1String&& path) { _configDirectory = std::move(path); }   //  default: <executable directory>/config
        void setLogPath(B1String&& path) { _logPath.second = std::move(path); }
        void setServerAddress(B1String&& address) { _serverAddress.second = std::move(address); }
        void setLogDays(int32 days) { _logDays.second = days; }
        void setAdminPort(int32 port) { _adminPort.second = port; }    //  run argument overrides config.json.
    };
}   //  !Ella

#endif  // !_E1BASE_CONF_FILE_READER_H
