/* -*- mode: c++ -*- */
#ifndef omiUintTableBlock_h
#define omiUintTableBlock_h

#pragma warning (disable: 4584)

//
// Includes
//
#include <assert.h>

// Begin local includes
#include <omiBlockedArray.h>
#include <omiBlkBitVect.h>

//
// Forward declarations
//
template <class Value>
class omiIntTableIterator;

template <class Value>
class omiUintTableIterator;

//
// Class definition
//

/////////////////////////////////////////////
// DNOTE: This class represent a Many:One FEUintTableBlock.
/////////////////////////////////////////////

template <class Value>
class omiUintTableBlock : private omiBlockedArray<Value>
{

public:

    omiUintTableBlock( unsigned int init_pointer_sz, unsigned int block_size );

    omiUintTableBlock( const omiUintTableBlock<Value>& tableblock );

    ~omiUintTableBlock();

    ////////////////////
    // Basic
    inline bool Remove(unsigned int key)
    {
        unsigned int cnt = tableMask.BitCount();
        tableMask.UnsetBit(key);
        return (cnt != tableMask.BitCount());
    }

    inline bool Insert(unsigned int key, const Value &val)
    {
        unsigned int cnt = tableMask.BitCount();
        tableMask.SetBit(key);
        omiBlockedArray<Value>::SetCell(key, val);
        return (cnt != tableMask.BitCount());
    }

    ////////////////////
    // Lookup a value:
    // This method is not key safe!!! don't call with !IsMember(key)
    inline const Value& ConstGet(unsigned int key) const
    {
        return omiBlockedArray<Value>::blockPointers[key>>omiBlockedArray<Value>::blockOrder][key&omiBlockedArray<Value>::blockModulus];
    }

    ////////////////////
    // Access a value
    // This method is not key safe!!! don't call with !IsMember(key)
    inline Value& Get(unsigned int key)
    {
        return omiBlockedArray<Value>::blockPointers[key>>omiBlockedArray<Value>::blockOrder][key&omiBlockedArray<Value>::blockModulus];
    }

    ////////////////////
    // Test membership
    inline bool IsMember(unsigned int key) const
    {
        return tableMask.GetBit(key);
    }

    // Return Size of Map
    int  Size() const { return tableMask.BitCount(); }

    // Is Map empty?
    bool IsEmpty() const { return tableMask.BitCount() == 0; }

    // Clear the Map
    void Clear();

private:

    omiBlkBitVect tableMask;
    friend class omiIntTableIterator<Value>;
    friend class omiUintTableIterator<Value>;
};

#define OMITABLEBLOCK_IMPL( VALUE, NAME ) \
template class omiUintTableBlock<VALUE>;

#define OMITABLEBLOCK_DECL( VALUE, NAME ) \
typedef omiUintTableBlock<VALUE> NAME;

#endif
