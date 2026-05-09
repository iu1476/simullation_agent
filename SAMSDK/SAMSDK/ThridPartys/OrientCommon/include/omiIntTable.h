/* -*- mode: c++ -*- */
#ifndef omiIntTable_h
#define omiIntTable_h

// Includes

// Begin local includes
#include <omiUintTable.h>

// Forward declarations

template <class Value>
struct cowDirect;

template <class Value>
class omiIntTableIterator;

// Class definition

template <class Value>
class omiIntTable
{
    friend struct cowDirect< omiIntTable<Value> >;
    friend class omiIntTableIterator<Value>;

public:

    omiIntTable();
    omiIntTable(unsigned int high_bit,
        unsigned int mid_bit,
        unsigned int init_pointer_sz);
    virtual ~omiIntTable();

    ////////////////////
    // Basic
    bool Remove(int key) {
        return (key < 0) ? negative->Remove(-key) : positive->Remove(key);
    }

    bool Insert(int key, const Value& v) {
        return (key < 0) ? negative->Insert(-key, v) : positive->Insert(key, v);
    }

    ////////////////////
    // Lookup a value:
    const Value& ConstGet(int key) const {
        return (key < 0) ? negative->ConstGet(-key) : positive->ConstGet(key);
    }
    bool ConstGetValue(int key, Value& val) const {
        return (key < 0) ? negative->ConstGetValue(-key, val) :
            positive->ConstGetValue(key, val);
    }

    ////////////////////
    // Access a value
    Value& Get(int key) {
        return (key < 0) ? negative->Get(-key) : positive->Get(key);
    }

    ////////////////////
    // Test membership
    bool IsMember(int key) const {
        return (key < 0) ? negative->IsMember(-key) : positive->IsMember(key);
    }

    // Return Size of Map
    int Size() const { return negative->Size() + positive->Size(); }

    // Is Map empty?
    bool IsEmpty() const { return negative->IsEmpty() && positive->IsEmpty(); }

    // Clear the Map
    void Clear() { negative->Clear(); positive->Clear(); }

    //Deep copy of this
    omiIntTable<Value>* Copy() const;

protected:

    omiIntTable(const omiIntTable<Value>& table);
    omiIntTable<Value>& operator=(const omiIntTable<Value>&);
    omiUintTableBlock<Value>* FindTableBlock(int tkey) const;

    omiUintTable<Value>* negative;
    omiUintTable<Value>* positive;
};

template <class Value>
class omiIntTableNode : public omiUintTableNode<Value>
{
public:

    omiIntTableNode() {}
    omiIntTableNode(int k, const Value* v);
};

template <class Value>
class omiIntTableIterator
{
public:

    omiIntTableIterator(const omiIntTable<Value>& table);
    omiIntTableIterator(const omiIntTable<Value>& table,
        int (*cmpFun)(const void*, const void*));

    void First();
    void Last();
    void Next();
    const Value& CurrentValue() const;
    int CurrentKey() const;
    bool IsDone() const;

private:

    int numNegative;
    int totalNegative;
    omiUintTableIterator<Value> niter;
    omiUintTableIterator<Value> piter;
    int (*compar)(const void*, const void*);
};

#define OMIINTTABLE_IMPL( VALUE, NAME ) \
template class omiIntTable<VALUE>; \
template class omiIntTableIterator<VALUE>; \
OMIUINTTABLE_IMPL(VALUE, NAME ## UINTTABLE);

#define OMIINTTABLE_DECL( VALUE, NAME ) \
typedef omiIntTable<VALUE> NAME;    \
typedef omiIntTableIterator<VALUE> NAME ## IT; \
typedef omiIntTableIterator<VALUE> NAME ## SIT; \
OMIUINTTABLE_DECL(VALUE, NAME ## UINTTABLE);

#endif