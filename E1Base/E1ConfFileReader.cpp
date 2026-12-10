//
// E1ConfFileReader.cpp
//
// Library: E1Base
// Package: E1Base
// Module:  E1Base
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Base.h"
#include "E1ConfFileReader.h"
#include "E1JSONReadWriter.h"

#include <B1Base/B1StringUtil.h>
#include <B1Base/B1SystemUtil.h>

using namespace Ella;

E1ConfFileReader::E1ConfFileReader()
    : _jsonReadWriter(std::make_shared<E1JSONReadWriter>())
    , _configDirectory(B1SystemUtil::getCurrentDirectory() + "/config")
    , _logPath("LogPath", "")
    , _serverAddress("ServerAddress", "")
    , _logDays("LogDays", 0)
    , _adminPort("AdminPort", 6379)
{
}

E1ConfFileReader::~E1ConfFileReader()
{
}

B1String E1ConfFileReader::implConfigFilePath() const
{
    return _configDirectory + "/config.json";
}

B1String E1ConfFileReader::implWorkerIDFilePath() const
{
    return _configDirectory + "/worker_id";
}

B1String E1ConfFileReader::defaultLogPath() const
{
    return B1SystemUtil::getCurrentDirectory() + "/appLog";
}

int32 E1ConfFileReader::defaultLogDays() const
{
    return 30 * 6;  //  6 month.
}

B1String E1ConfFileReader::implToString() const
{
    B1String result;
    result.appendf("\nconfig_logPath(empty to default):[%s], default:[%s]", logPath().cString(), defaultLogPath().cString());
    result.appendf("\nconfig_logDays(0 to default):[%d], default[%d]", logDays(), defaultLogDays());
    result.appendf("\nconfig_adminPort:[%d]", adminPort());
    result.appendf("\nconfig_serverAddress:[%s]", serverAddress().cString());
    return result;
}

bool E1ConfFileReader::implLoad(const B1String& filePath)
{
    if (B1SystemUtil::isFileExist(filePath) != true) {
        return false;
    }
    if (readJSON(filePath) != true) {
        return false;
    }
    if (readData() != true) {
        return false;
    }
    if (validate() != true) {
        return false;
    }
    return true;
}

bool E1ConfFileReader::implSave(const B1String& filePath)
{
    if (validate() != true) {
        return false;
    }
    if (writeData() != true) {
        return false;
    }
    B1String directoryPath = filePath.copy();
    B1StringUtil::removeLastPathComponent(&directoryPath);
    B1SystemUtil::createDirectory(directoryPath);
    return writeJSON(filePath);
}

bool E1ConfFileReader::validate() const
{
    return adminPort() > 0 && adminPort() <= UINT16_MAX;
}

bool E1ConfFileReader::readData()
{
    getData(&_logPath);
    getData(&_logDays);
    getData(&_serverAddress);
    if (getData(&_adminPort) != true) {
        return false;
    }
    return true;
}

bool E1ConfFileReader::writeData()
{
    putData(_logPath);
    putData(_logDays);
    putData(_serverAddress);
    if (putData(_adminPort) != true) {
        return false;
    }
    return true;
}

bool E1ConfFileReader::readJSON(const B1String& filePath)
{
    return _jsonReadWriter->readJSON(filePath);
}

bool E1ConfFileReader::writeJSON(const B1String& filePath)
{
    return _jsonReadWriter->writeJSON(filePath);
}

bool E1ConfFileReader::getBool(const B1String& path, bool* value) const
{
    return _jsonReadWriter->get(path, value);
}

bool E1ConfFileReader::getInt32(const B1String& path, int32* value) const
{
    return _jsonReadWriter->get(path, value);
}

bool E1ConfFileReader::getString(const B1String& path, B1String* value) const
{
    std::string string;
    if (_jsonReadWriter->get(path, &string) != true) {
        return false;
    }
    value->from(std::move(string));
    return true;
}

bool E1ConfFileReader::getData(DataBool* data) const
{
    return getBool(data->first, &data->second);
}

bool E1ConfFileReader::getData(DataInt32* data) const
{
    return getInt32(data->first, &data->second);
}

bool E1ConfFileReader::getData(DataString* data) const
{
    return getString(data->first, &data->second);
}

bool E1ConfFileReader::putBool(const B1String& path, bool value)
{
    return _jsonReadWriter->put(path, value);
}

bool E1ConfFileReader::putInt32(const B1String& path, int32 value)
{
    return _jsonReadWriter->put(path, value);
}

bool E1ConfFileReader::putString(const B1String& path, const B1String& value)
{
    return _jsonReadWriter->put(path, value.to_string());
}

bool E1ConfFileReader::putData(const DataBool& data)
{
    return putBool(data.first, data.second);
}

bool E1ConfFileReader::putData(const DataInt32& data)
{
    return putInt32(data.first, data.second);
}

bool E1ConfFileReader::putData(const DataString& data)
{
    return putString(data.first, data.second);
}

B1String E1ConfFileReader::toString() const
{
    return implToString();
}

bool E1ConfFileReader::load(const B1String& filePath)
{
    return implLoad(filePath);
}

bool E1ConfFileReader::save(const B1String& filePath)
{
    return implSave(filePath);
}

B1String E1ConfFileReader::configFilePath() const
{
    return implConfigFilePath();
}

bool E1ConfFileReader::loadDefault()
{
    return implLoad(configFilePath());
}

bool E1ConfFileReader::saveDefault()
{
    return implSave(configFilePath());
}

B1String E1ConfFileReader::workerIDFilePath() const
{
    return implWorkerIDFilePath();
}

B1String E1ConfFileReader::logPath() const
{
    return _logPath.second.isEmpty() ? defaultLogPath() : _logPath.second.copy();
}

int32 E1ConfFileReader::logCounts() const
{
    const int32 hoursPerDay = 24;
    return hoursPerDay * (logDays() > 0 ? logDays() : defaultLogDays());
}
