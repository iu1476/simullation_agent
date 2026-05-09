/* -*- mode: c++ -*- */
#ifndef HashTable_h
#define HashTable_h

//
// Forward Declarations
//

template <class Key, class Value>
class HashTableEntry;

template <class Key, class Value>
class HashTable;

//
// Includes
//

// Begin local includes
#include <qglobal.h>
#include <HashFuncs.h>

//
// Constants
//

//
// Class definition
//

template <class Key, class Value>
class HashIterator;

template <class Key, class Value>
class HashTable;

// ----------------------------------------------------------------------------
// HashTableEntry  --  an entry in the hashtable
// ----------------------------------------------------------------------------

template <class Key, class Value>
class HashTableEntry
{
    friend class HashTable<Key, Value>;

private:
    HashTableEntry(Key key, Value val) 
	:key_(key), val_(val), next_(0)
    { }

    Key                             key_;
    Value                           val_;
    HashTableEntry<Key, Value>*     next_;
};

struct iterState
{
    iterState(uint idx, uint off)
	: index(idx), offset(off)
    { }

    uint index;
    uint offset;
};


// ----------------------------------------------------------------------------
// HashTable  --  the hash table
// ----------------------------------------------------------------------------

template <class Key, class Value>
class HashTable
{
public:

    enum { HASH_RANGE = 2047 };

    HashTable (uint size = HASH_RANGE);

    ~HashTable();

    void Clear ();

    // Insert the Key Value pair into the HAshTable
    void Insert (const Key& key, const Value& val, 
		 int (*hashFun)(const Key&, uint) = 0,
		 bool (*eqFun)(const Key&, const Key&) = 0);

    // Lookup the key and return the Value
    // Returns false if key not found
    bool LookUp (const Key& key, Value& val, 
		 int (*hashFun)(const Key&, uint) = 0,
		 bool (*eqFun)(const Key&, const Key&) = 0) const;

    // delete the key,value pair given the key
    void Delete (const Key& key, 
		 int (*hashFun)(const Key&, uint) = 0,
		 bool (*eqFun)(const Key&, const Key&) = 0);

    // for iteration via iterator
    iterState First() const;
    iterState Next(const iterState&) const;
    Value     CurrentValue(const iterState&) const;
    Key       CurrentKey(const iterState&) const;

private:
    // explicitly not provided
    HashTable (const HashTable<Key, Value>&);
    HashTable<Key, Value> operator= 
	(const HashTable<Key, Value>&);

    HashTableEntry<Key, Value>** array_;
    uint                       size_;
};

template <class Key, class Value>
class HashIterator
{
public:
    HashIterator(const HashTable<Key, Value>& tbl)
	: table_(tbl), cursor_(0, 0)
    { }

    void   First() {
	cursor_ = table_.First();
    }

    void   Next() {
	if (!IsDone())
	    cursor_ =  table_.Next(cursor_);
    }

    bool   IsDone() const {
	return cursor_.offset == 0;
    }

    Value  CurrentValue() const {
	return table_.CurrentValue(cursor_);
    }

    Key  CurrentKey() const {
	return table_.CurrentKey(cursor_);
    }

private:
    const HashTable<Key, Value> &table_;
    iterState                   cursor_;
};
    

#endif  // #ifdef HashTable_h
