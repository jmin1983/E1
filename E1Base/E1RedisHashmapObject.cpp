//
// E1RedisHashmapObject.cpp
//
// Library: E1Base
// Package: E1Base
// Module:  E1Base
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Base.h"
#include "E1RedisHashmapObject.h"

#include <B1Redic/B1RedisDirectClient.h>

#include <boost/property_tree/json_parser.hpp>
#include <boost/property_tree/ptree.hpp>

#include <map>
#include <sstream>
#include <vector>

using namespace Ella;

namespace {
    bool makeHashmap(const B1Object& object, std::map<B1String, B1String>* out)
    {
        B1String json;
        if (object.archiveToString(&json) != true) {
            return false;
        }
        try {
            boost::property_tree::ptree tree;
            std::istringstream iss(json.to_string());
            boost::property_tree::read_json(iss, tree);
            for (const auto& child : tree) {
                if (child.second.empty()) {
                    out->insert(std::make_pair(B1String(std::string(child.first)), B1String(std::string(child.second.data()))));
                }
                else {
                    //  wrapped so that an array is written as [...].
                    boost::property_tree::ptree wrapper;
                    wrapper.push_back(std::make_pair(std::string("v"), child.second));
                    std::ostringstream oss;
                    boost::property_tree::write_json(oss, wrapper, false);
                    std::string text = oss.str();
                    const size_t begin = text.find(':') + 1;
                    const size_t end = text.rfind('}');
                    out->insert(std::make_pair(B1String(std::string(child.first)), B1String(text.substr(begin, end - begin))));
                }
            }
        }
        catch (...) {
            return false;
        }
        return true;
    }

    bool readHashmap(const std::map<B1String, B1String>& map, B1Object* object)
    {
        try {
            boost::property_tree::ptree tree;
            for (const auto& field : map) {
                const std::string& value = field.second.to_string();
                boost::property_tree::ptree child;
                bool isTree = false;
                if (value.empty() != true && (value.front() == '{' || value.front() == '[')) {
                    try {
                        boost::property_tree::ptree wrapper;
                        std::istringstream iss("{\"v\":" + value + "}");
                        boost::property_tree::read_json(iss, wrapper);
                        child = wrapper.get_child("v");
                        isTree = true;
                    }
                    catch (...) {
                        child.clear();
                    }
                }
                if (isTree != true) {
                    child.put_value(value);
                }
                tree.push_back(std::make_pair(field.first.to_string(), child));
            }
            std::ostringstream oss;
            boost::property_tree::write_json(oss, tree, false);
            object->unarchiveFromString(B1String(oss.str()));
        }
        catch (...) {
            return false;
        }
        return true;
    }
}

E1RedisHashmapObject::E1RedisHashmapObject()
    : B1Object()
{
}

E1RedisHashmapObject::~E1RedisHashmapObject()
{
}

bool E1RedisHashmapObject::writeToRedisNow(B1RedisDirectClient* client) const
{
    auto key = redisKey();
    if (key.isEmpty() || isValidToMakeRedisString() != true) {
        return false;
    }
    std::map<B1String, B1String> hashmap;
    if (makeHashmap(*this, &hashmap) != true || hashmap.empty()) {
        return false;
    }
    std::vector<B1String> args;
    args.reserve(hashmap.size() * 2 + 2);
    args.push_back("HMSET");
    args.push_back(std::move(key));
    for (auto& field : hashmap) {
        args.push_back(field.first.copy());
        args.push_back(std::move(field.second));
    }
    return client->blockedCommand(args);
}

bool E1RedisHashmapObject::writeToRedis(B1RedisDirectClient* client) const
{
    auto key = redisKey();
    if (key.isEmpty() || isValidToMakeRedisString() != true) {
        return false;
    }
    std::map<B1String, B1String> hashmap;
    if (makeHashmap(*this, &hashmap) != true || hashmap.empty()) {
        return false;
    }
    return client->hmset(key, hashmap, true);
}

bool E1RedisHashmapObject::writeWorkerToRedis(B1RedisDirectClient* client, int32 siteWorkerID) const
{
    auto key = redisKey();
    if (key.isEmpty() || isValidToMakeRedisString() != true) {
        return false;
    }
    std::map<B1String, B1String> hashmap;
    if (makeHashmap(*this, &hashmap) != true || hashmap.empty()) {
        return false;
    }
    return client->hmset(B1String::formatAs("Worker%s:%d", key.cString(), siteWorkerID), hashmap, true);
}

bool E1RedisHashmapObject::readFromRedis(B1RedisDirectClient* client)
{
    auto key = redisKey();
    if (key.isEmpty()) {
        assert(false);
        return false;
    }
    std::map<B1String, B1String> hashmap;
    if (client->hgetall(key, &hashmap) != true || hashmap.empty()) {
        return false;
    }
    return readHashmap(hashmap, this);
}
