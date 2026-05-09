/* -*- mode: c++ -*- */
#ifndef cowMapUtils_h
#define cowMapUtils_h

//
// Forward declarations
//
template<class Key, class Value> class cowMap;

//
// Begin Local Includes
//
#include <cowList.h>

template<class Key, class Value>
class cowMapUtils
{
public:
    static cowList<Key> cowKeys(const cowMap<Key,Value> &map);

    static cowList<Value> cowValues(const cowMap<Key,Value> &map);
};

//
// Macro for instantiating the cow_MapUtils this goes into the .C file,
// don't forget to include the cow_MapUtils.T
//
#define COWMAPUTILS_IMPL(Key,Value)\
template class cowMapUtils<Key, Value>;


#endif  // #ifdef cow_MapUtils_h
