//
// E1JSONReadWriter.cpp
//
// Library: E1Base
// Package: E1Base
// Module:  E1Base
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1Base.h"
#include "E1JSONReadWriter.h"

#include <boost/property_tree/json_parser.hpp>

using namespace Ella;

E1JSONReadWriter::E1JSONReadWriter()
    : _pt()
{
}

E1JSONReadWriter::~E1JSONReadWriter()
{
}

bool E1JSONReadWriter::readJSON(const B1String& filePath)
{
    try {
        boost::property_tree::read_json(filePath.to_string(), _pt);
    }
    catch (...) {
        return false;
    }
    return true;
}

bool E1JSONReadWriter::writeJSON(const B1String& filePath)
{
    try {
        boost::property_tree::write_json(filePath.to_string(), _pt);
    }
    catch (...) {
        return false;
    }
    return true;
}
