//
// E1ProductIdentifier.cpp
//
// Library: E1Base
// Package: E1Base
// Module:  E1Base
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Base.h"
#include "E1Consts.h"
#include "E1ProductIdentifier.h"

#include <B1Base/B1SystemUtil.h>
#include <B1Redic/B1RedisDirectClient.h>

#include <cctype>
#include <fstream>
#include <sstream>

using namespace Ella;

E1ProductIdentifier::E1ProductIdentifier(int32 serviceID)
    : _serviceID(serviceID)
    , _site(SITE_UNKNOWN)
    , _type(TYPE_UNKNOWN)
    , _controllerType(CONTROLLER_TYPE_UNKNOWN)
    , _siteWorkerID(E1Consts::ID_INVALID)
    , _timeZone("Asia/Shanghai")
    , _workerID()
{
}

E1ProductIdentifier::~E1ProductIdentifier()
{
}

bool E1ProductIdentifier::normalizeWorkerID(const B1String& source, B1String* result)
{
    std::string hex;
    for (char c : source.to_string()) {
        if (std::isxdigit(static_cast<unsigned char>(c))) {
            hex.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
        }
        else if ('-' == c || std::isspace(static_cast<unsigned char>(c))) {
            continue;   //  accept uuid format and trailing new line.
        }
        else {
            return false;
        }
    }
    if (CONSTS_WORKER_ID_HEX_LENGTH != hex.length()) {
        return false;
    }
    result->from(std::move(hex));
    return true;
}

int32 E1ProductIdentifier::toInt32(const B1String& string, int32 defaultValue)
{
    if (string.isEmpty()) {
        return defaultValue;
    }
    try {
        return string.toInt32();
    }
    catch (...) {}
    return defaultValue;
}

bool E1ProductIdentifier::implGetProductSite(const B1String& siteString)
{
    const int32 site = toInt32(siteString, SITE_UNKNOWN);
    if (site < SITE_RESERVED_BEGIN) {
        return false;
    }
    _site = site;
    return true;
}

bool E1ProductIdentifier::implGetProductType(const B1String& typeString)
{
    const int32 type = toInt32(typeString, TYPE_UNKNOWN);
    if (type < TYPE_RESERVED_BEGIN) {
        return false;
    }
    _type = type;
    return true;
}

bool E1ProductIdentifier::loadWorkerID(const B1String& filePath)
{
    if (B1SystemUtil::isFileExist(filePath) != true) {
        return false;
    }
    std::ifstream file(filePath.to_string());
    if (file.is_open() != true) {
        return false;
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    B1String workerID;
    if (normalizeWorkerID(B1String(buffer.str()), &workerID) != true) {
        return false;
    }
    _workerID = std::move(workerID);
    return true;
}

bool E1ProductIdentifier::getProductInfo(B1RedisDirectClient* redisReader)
{
    auto timeZoneString = redisReader->hmget(productInfoKey(), "TimeZone");
    if (timeZoneString.isEmpty() != true) {
        _timeZone = std::move(timeZoneString);
    }
    _siteWorkerID = toInt32(redisReader->hmget(productInfoKey(), "SiteWorkerID"), E1Consts::ID_INVALID);
    if (E1Consts::isValidID(_siteWorkerID) != true) {
        _siteWorkerID = E1Consts::ID_INVALID;
    }
    _controllerType = toInt32(redisReader->hmget(productInfoKey(), "ControllerType"), CONTROLLER_TYPE_UNKNOWN);
    return implGetProductSite(redisReader->hmget(productInfoKey(), "Site")) && implGetProductType(redisReader->hmget(productInfoKey(), "Type"));
}

B1String E1ProductIdentifier::toProductSiteString() const
{
    B1String siteString;
    if (implToProductSiteString(&siteString) != true) {
        return B1String::formatAs("UNKNOWN[%d]", _site);
    }
    return siteString;
}

B1String E1ProductIdentifier::toProductTypeString() const
{
    B1String typeString;
    if (implToProductTypeString(&typeString) != true) {
        return B1String::formatAs("UNKNOWN[%d]", _type);
    }
    return typeString;
}

B1String E1ProductIdentifier::serviceName() const
{
    if (E1Consts::isFrameworkServiceID(_serviceID)) {
        return E1Consts::toServiceName(_serviceID);
    }
    return implServiceName(_serviceID);
}

B1String E1ProductIdentifier::toString() const
{
    return B1String::formatAs("Product: site[%s], type[%s], controller_type[%d], site_worker_id[%d], worker_id[%s]",
        toProductSiteString().cString(), toProductTypeString().cString(), _controllerType, _siteWorkerID, _workerID.cString());
}

const B1String& E1ProductIdentifier::productInfoKey()
{
    static const B1String s_productInfoKey("System:ProductInfo");
    return s_productInfoKey;
}
