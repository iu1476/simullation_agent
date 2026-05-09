/* -*- mode: c++ -*- */
#ifndef omiUintTable_h
#define omiUintTable_h

// Includes

#include <assert.h>

// Begin local includes
#include <omiBlkBitVectTrav.h>
#include <omiBlockedArray.h>
#include <omiUintTableBlock.h>

// Forward declarations

template <class Value>
class omiUintTableIterator;

template <class Value>
struct cowDirect;

// Class definition

template <class Value>
class omiUintTable
{
    friend struct cowDirect< omiUintTable<Value> >;
    friend class omiUintTableIterator<Value>;

public:

    omiUintTable();
    omiUintTable(unsigned int high_bit,
        unsigned int mid_bit,
        unsigned int init_pointer_sz);
    ~omiUintTable();

    ////////////////////
    // Basic
    bool Remove(unsigned int);
    bool Insert(unsigned int, const Value&);

    ////////////////////
    // Lookup a value:
    inline const Value& ConstGet(unsigned int key) const
    {
        return FindTableBlock(key)->ConstGet(key & keyModulus);
    }

    inline bool ConstGetValue(unsigned int key, Value& value) const
    {
        unsigned int keymod = key & keyModulus;
        const omiUintTableBlock<Value>* tblk = FindTableBlock(key);
        if ((tblk != 0) && tblk->IsMember(keymod))
        {
            value = tblk->ConstGet(keymod);
            return true;
        }
        return false;
    }

    ////////////////////
    // Access a value
    inline Value& Get(unsigned int key)
    {
        return FindTableBlock(key)->Get(key & keyModulus);
    }

    ////////////////////
    // Test membership
    inline bool IsMember(unsigned int key) const
    {
        const omiUintTableBlock<Value>* tblk = FindTableBlock(key);
        return (tblk != 0) ? tblk->IsMember(key & keyModulus) : false;
    }

    // Return Size of Map
    int Size() const { return tableSize; }

    // Is Map empty?
    bool IsEmpty() const { return tableSize == 0; }

    // Clear the Map
    void Clear();

    //Deep copy of this
    omiUintTable<Value>* Copy() const;

    omiUintTableBlock<Value>* FindTableBlock(unsigned int tkey) const
    {
        unsigned int index = tkey >> keyShift;
        return (index < currentBlockSize) ? tableBlocks[index] : 0;
    }

    unsigned int KeyModulus() const { return keyModulus; }

private:

    void Initialize(unsigned int high_bit,
        unsigned int mid_bit,
        unsigned int init_pointer_sz);

    omiUintTable(const omiUintTable<Value>& table);
    omiUintTable<Value>& operator=(const omiUintTable<Value>&);
    omiUintTableBlock<Value>** tableBlocks;
    int tableSize;
    int currentBlockSize;
    unsigned int keyModulus;
    unsigned int keyShift;
    unsigned int initPointerSz;
    unsigned int blockOrder;
};

template <class Value>
class omiUintTableNode
{
public:

    omiUintTableNode() : key(0), value(0) {}
    omiUintTableNode(unsigned int k, const Value* v) : key(k), value(v) {}
    unsigned int key;
    const Value* value;
};

template <class Value>
class omiUintTableIterator
{
public:
    omiUintTableIterator(const omiUintTable<Value>& table);
    omiUintTableIterator(const omiUintTable<Value>& table, int (*cmpFun)(const void*, const void*));

    ~omiUintTableIterator();

    void First();

    void Next();
    void Last();

    void Previous();

    const Value& CurrentValue() const;
    unsigned int CurrentKey() const;

    bool IsDone() const;

    bool NextBlock();
    bool PreviousBlock();

private:

    const omiUintTable<Value>& tableRef; // this
    unsigned int currentKey;            // this + 8
    unsigned int currentOffset;         // this + 12
    int currentIndex;                   //  this + 16
    const omiUintTableBlock<Value>* currentBlock;    // this + 24
    omiBlkBitVectTrav* currentBlockTrav;      // this + 32
    bool isDone;                                    // this + 40
    int (*compar)(const void*, const void*);      // this + 48
    omiUintTableNode<Value>** tmpArray;              // this + 56
};

#define OMIUINTTABLE_IMPL( VALUE, NAME ) \
template class omiUintTable<VALUE>; \
template class omiUintTableIterator<VALUE>; \
template class omiUintTableNode<VALUE>; \
OMIBLOCKEDARRAY_IMPL(VALUE); \
OMITABLEBLOCK_IMPL(VALUE, NAME ## TABLEBLOCK);

#define OMIUINTTABLE_DECL( VALUE, NAME ) \
typedef omiUintTable<VALUE> NAME;    \
typedef omiUintTableIterator<VALUE> NAME ## IT; \
typedef omiUintTableIterator<VALUE> NAME ## SIT; \
OMIBLOCKEDARRAY_DECL(VALUE, NAME ## BLOCKEDARRAY ); \
OMITABLEBLOCK_DECL(VALUE, NAME ## TABLEBLOCK);

#endif
