/* -*- mode: c++ -*- */
#ifndef cowBtreeUtils_h
#define cowBtreeUtils_h

//
// Forward declarations
//
template<class Key, class Value> class cowBtree;

//
// Begin Local Includes
//
#include <cowList.h>

template<class Key, class Value>
class cowBtreeUtils
{
public:
    static cowList<Key> cowKeys(const cowBtree<Key,Value> &btree);
    static cowList<Value> cowValues(const cowBtree<Key,Value> &btree);
};

#define COWBTREEUTILS_DECL(Key, Value)

//
// Macro for instantiating the cow_BtreeUtils this goes into the .C file,
// don't forget to include the cow_BtreeUtils.T
//
#define COWBTREEUTILS_IMPL(Key,Value)\
template class cowBtreeUtils<Key, Value>;


#endif  // #ifdef cow_BtreeUtils_h
