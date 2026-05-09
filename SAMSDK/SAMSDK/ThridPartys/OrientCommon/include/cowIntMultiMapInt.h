/* -*- mode: c++ -*- */
#ifndef cowIntMultiMapInt_h
#define cowIntMultiMapInt_h

// Begin local includes

#include <cowCOW.h>
#include <omiIntMultiMapInt.h>
#include <cowListInt.h>

// Forward declaration

class cowIntMultiMapIntIT;

// Class definition

COWCOW_DECL(omiIntMultiMapInt);

class cowIntMultiMapInt
{
    friend class cowIntMultiMapIntIT;

public:

    cowIntMultiMapInt() : tbl(new omiIntMultiMapInt()) {}
    bool Remove(const int& key, const int& value) { return tbl.Get().Remove(key, value); }
    bool Remove(const int& key) { return tbl.Get().Remove(key); }
    bool Insert(const int& key, const int& value) {
        return tbl.Get().Insert(key, value);
    }
    bool InsertUnique(const int& key, const int& value) {
        return tbl.Get().InsertUnique(key, value);
    }

    const int& ConstGet(const int& key) const {
        return tbl.ConstGet().ConstGetFirst(key)->value;
    }
    int& Get(const int& key) { return tbl.Get().GetFirst(key)->value; }
    bool IsMember(const int& key) const {
        return tbl.ConstGet().IsMember(key);
    }

    bool IsMember(const int& key, const int& value) const {
        return tbl.ConstGet().IsMember(key, value);
    }
    int Size() const { return tbl.ConstGet().Size(); }
    bool IsEmpty() const { return tbl.ConstGet().IsEmpty(); }
    void Clear() { tbl.Get().Clear(); }

    void ConstGetValues(const int& key, cowListInt& values) const
    {
        omiIntMultiMapInt::LinkPtr ptr = tbl.ConstGet().ConstGetFirst(key);
        while (ptr)
        {
            values.Append(ptr->value);
            ptr = ptr->next;
        }
    }

private:

    omiIntMultiMapIntCOW tbl;
};

// Const Iterator over Map

class cowIntMultiMapIntIT
{
public:

    cowIntMultiMapIntIT(const cowIntMultiMapInt& t) :
        iter(t.tbl.ConstGet()) {}

    void First() { iter.First(); }

    void Next() { iter.Next(); }

    bool IsDone() const { return iter.IsDone(); }

    const int& CurrentValue() const {
        return iter.CurrentValue();
    }

    int CurrentKey() const { return iter.CurrentKey(); }

private:

    omiIntMultiMapIntIT iter;
};

typedef cowIntMultiMapIntIT cowIntMultiMapIntSIT;

#endif // cowIntMultiMapInt_h