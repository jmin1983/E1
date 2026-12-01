//
// E1JSONReadWriter.h
//
// Library: E1Base
// Package: E1Base
// Module:  E1Base
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1BASE_JSON_READ_WRITER_H
#define _E1BASE_JSON_READ_WRITER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <boost/property_tree/ptree.hpp>

namespace Ella {
    //  same as D1JSONReadWriter. include this only in .cpp files: boost/property_tree/ptree.hpp slows down the compile.
    class E1JSONReadWriter {
    public:
        E1JSONReadWriter();
        virtual ~E1JSONReadWriter();
    protected:
        boost::property_tree::ptree _pt;
    public:
        bool readJSON(const B1String& filePath);
        bool writeJSON(const B1String& filePath);
        template<class T>
        bool get(const B1String& path, T* value) const
        {
            try { *value = _pt.get<T>(path.to_string()); }
            catch (...) { return false; }
            return true;
        }
        template<class T>
        bool put(const B1String& path, const T& value)
        {
            try { _pt.put(path.to_string(), value); }
            catch (...) { return false; }
            return true;
        }
    };
}   //  !Ella

#endif  // !_E1BASE_JSON_READ_WRITER_H
