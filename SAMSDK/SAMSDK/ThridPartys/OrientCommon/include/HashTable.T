/* -*- mode: c++ -*- */
#ifndef HashTable_T
#define HashTable_T
//
// Includes
//

#include <assert.h>

// Begin local includes
#include <HashTable.h>

//
// Static variables
//

template <class Key, class Value>
HashTable<Key, Value>::HashTable(uint size)
{
    array_ = static_cast<HashTableEntry<Key, Value>**>(malloc(sizeof(HashTableEntry<Key, Value>*) * size));

    assert(array_ != 0);   // Verify allocation

    size_ = size;
    for (uint i = 0; i < size_; i++)
    {
        array_[i] = 0;
    }
}
template <class Key, class Value>
HashTable<Key, Value>::~HashTable()
{
    Clear();
    free(array_);
}

template <class Key, class Value>
void HashTable<Key, Value>::Clear(void)
{
    for (uint i = 0; i < size_; i++)
    {
        while (array_[i] != 0)
        {
            HashTableEntry<Key, Value>* entry = array_[i]->next_;
            delete array_[i];
            array_[i] = entry;
        }
    }
}

// Ternary operators with function pointers caused problems on NT, so
// they were eliminated at the cost of some source code bloat

template <class Key, class Value>
void HashTable<Key, Value>::Insert(
    const Key& key,
    const Value& value,
    int   (*hashFun)(const Key&, uint),   // hashing OIDs by value
    bool  (*eqFun)(const Key&, const Key&)  // for eq on key
)
{
    HashTableEntry<Key, Value>* entry;
    int index = 0;
    bool isEqual = false;

    if (hashFun)
        index = hashFun(key, size_);
    else
        index = HashValue(key, size_);

    // Update Existing Entry If Available
    entry = array_[index];
    while (entry)
    {
        if (eqFun)
            isEqual = eqFun((Key)entry->key_, (Key)key);
        else
            isEqual = bool(entry->key_ == key);

        if (isEqual)
        {
            entry->val_ = value;
            return;
        }
        entry = entry->next_;
    }

    // Add New Entry To Hashtable
    entry = new HashTableEntry<Key, Value>(key, value);
    assert(entry != 0);   // Verify allocation
    entry->next_ = array_[index];
    array_[index] = entry;
    return;
}

// Ternary operators with function pointers caused problems on NT, so
// they were eliminated at the cost of some source code bloat

template <class Key, class Value>
bool HashTable<Key, Value>::LookUp(
    const Key& key,
    Value& value,
    int   (*hashFun)(const Key&, uint),   // hashing OIDs by value
    bool  (*eqFun)(const Key&, const Key&)  // for eq on key
) const
{
    int index = 0;
    bool notEqual = false;

    if (hashFun)
        index = hashFun(key, size_);
    else
        index = HashValue(key, size_);

    HashTableEntry<Key, Value>* entry = array_[index];
    if (!entry)
        return false;

    do {
        if (eqFun)
            notEqual = bool(!eqFun((Key)entry->key_, (Key)key));
        else
            notEqual = bool(entry->key_ != key);

        if (notEqual)
            entry = entry->next_;
    } while (entry && notEqual);

    if (!entry)
        return false;

    value = entry->val_;
    return true;
}


// Ternary operators with function pointers caused problems on NT, so
// they were eliminated at the cost of some source code bloat

template <class Key, class Value>
void HashTable<Key, Value>::Delete(
    const Key& key,
    int   (*hashFun)(const Key&, uint),   // hashing OIDs by value
    bool  (*eqFun)(const Key&, const Key&)  // for eq on key
)
{
    int index = 0;
    bool isEqual = false;

    if (hashFun)
        index = hashFun(key, size_);
    else
        index = HashValue(key, size_);

    HashTableEntry<Key, Value>* ptr1 = 0;
    HashTableEntry<Key, Value>* ptr2 = array_[index];

    while (ptr2)
    {
        if (eqFun)
            isEqual = eqFun((Key)ptr2->key_, (Key)key);
        else
            isEqual = bool(ptr2->key_ == key);

        if (isEqual)
        {
            if (ptr2 == array_[index])
                array_[index] = ptr2->next_;
            else
                ptr1->next_ = ptr2->next_;
            delete ptr2;
            return;
        }
        ptr1 = ptr2;
        ptr2 = ptr2->next_;
    }
}


//
// Following is to support iteration. See dbm/dbm_LoadMap.h and 
// dbm/impl/dbm_LoadMap.C for an example of its use.
//

//
// First(): Must be called before using the iterator, or your loop
// will just end because IsDone will be true for a newly created
// iterator that has not had First() called. The standard way of
// using:
//
//     Iterator i(ht);
//
//     for (i.First(); ! i.IsDone(); i.Next())
//     {
// 	cerr << i.CurrentValue() << endl;
//     }
//

template <class Key, class Value>
iterState
HashTable<Key, Value>::First() const
{
    for (uint i = 0; i < size_; i++)
    {
        if (array_[i] != 0)
        {
            // slightly unusual: we return 1 for the first offset so that
            // zero is used only to mean we haven't been set or we are Done
            return iterState(i, 1);
        }
    }
    return iterState(0, 0);
}

//
// Next() is safe to call after a deletion
//

template <class Key, class Value>
iterState
HashTable<Key, Value>::Next(
    const iterState& pos
) const
{
    // invariant: iterator ! IsDone()
    assert(pos.offset != 0);

    // but we don't really know if the cursor values are valid because
    // someone may have deleted entries. So re-establish them.

    uint i;
    // find the current entry
    HashTableEntry<Key, Value>* entry = array_[pos.index];
    if (entry == 0)
        goto find_next;

    for (i = 1; entry && i < pos.offset; i++)
        entry = entry->next_;
    if (entry == 0)
        goto find_next;

    // if there is a next one in the chain, return cursor pointing to it
    if (entry->next_ != 0)
        return iterState(pos.index, i + 1);

find_next:
    // no next one, so find the next non-zero index
    for (i = pos.index + 1; i < size_; i++)
    {
        if (array_[i] != 0)
        {
            return iterState(i, 1);
        }
    }
    return iterState(0, 0);
}

//
// Note: It is safe to delete the curent item, and then to use
//       Next(); however, it is patently unsafe to Delete the current
//       item pointed to by the iterator, and then expect to be able to
//       retrieve the CurrentValue() ! The following code will trigger
//       the assert:
//
//         cerr << "Now triggering assert:" << endl;
//         for (i.First(); ! i.IsDone(); i.Next())
//         {
//             uint val = i.CurrentValue();
//             ht.Delete(val);
//             cerr << i.CurrentValue() << endl;
//         }
//

template <class Key, class Value>
Value
HashTable<Key, Value>::CurrentValue
(
    const iterState& pos
) const
{
    // invariant: iterator ! IsDone()
    assert(pos.offset != 0);
    HashTableEntry<Key, Value>* entry = array_[pos.index];

    // stroll down chain looking for entry pointer in cursor
    for (uint i = 1; entry && i < pos.offset; i++)
        entry = entry->next_;

    // for now assert; before shipping may want to turn into exception.  an
    // example of why this could fail: someone had an iterator pointing to
    // an item, and then they deleted it
    assert(entry != 0);

    return entry->val_;
}

//
// Note: It is safe to delete the cureent item, and then to use
//       Next(); however, it is patently unsafe to Delete the current
//       item pointed to by the iterator, and then expect to be able to
//       retrieve the CurrentKey() ! The following code will trigger the
//       assert:
//
//          cerr << "Now triggering assert:" << endl;
//          for (i.First(); ! i.IsDone(); i.Next())
//          {
// 	     uint val = i.CurrentKey();
// 	     ht.Delete(val);
// 	     cerr << i.CurrentKey() << endl;
//          }
//

template <class Key, class Value>
Key
HashTable<Key, Value>::CurrentKey
(
    const iterState& pos
) const
{
    // invariant: iterator ! IsDone()
    assert(pos.offset != 0);
    HashTableEntry<Key, Value>* entry = array_[pos.index];

    // stroll down chain looking for entry pointer in cursor
    for (uint i = 1; entry && i < pos.offset; i++)
        entry = entry->next_;

    // for now assert; before shipping may want to turn into exception.  an
    // example of why this could fail: someone had an iterator pointing to
    // an item, and then they deleted it
    assert(entry != 0);

    return entry->key_;
}

#endif