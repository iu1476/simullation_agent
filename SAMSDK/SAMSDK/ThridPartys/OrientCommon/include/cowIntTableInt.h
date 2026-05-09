/* -*- mode: c++ -*- */
#ifndef cowIntTableInt_h
#define cowIntTableInt_h

// Begin local includes

#include <cowCOW.h>
#include <omiIntTableInt.h>

// Forward declaration

class cowIntTableIntIT;

// Class definition

COWCOW_DECL(omiIntTableInt);

class cowIntTableInt
{
    friend class cowIntTableIntIT;

public:

    cowIntTableInt() : tbl(new omiIntTableInt()) {}
    bool Remove(const int& key) { return tbl.Get().Remove(key); }
    bool Insert(const int& key, const int& value) {
        return tbl.Get().Insert(key, value);
    }
    const int& ConstGet(const int& key) const {
        return tbl.ConstGet().ConstGet(key);
    }
    bool ConstGetValue(const int& key, int& val) const {
        return tbl.ConstGet().ConstGetValue(key, val);
    }
    int& Get(const int& key) { return tbl.Get().Get(key); }
    bool IsMember(const int& key) const {
        return tbl.ConstGet().IsMember(key);
    }
    int Size() const { return tbl.ConstGet().Size(); }
    bool IsEmpty() const { return tbl.ConstGet().IsEmpty(); }
    void Clear() { tbl.Get().Clear(); }

private:

    omiIntTableIntCOW tbl;
};

// Const Iterator over Map

class cowIntTableIntIT
{
public:

    cowIntTableIntIT(const cowIntTableInt& t) :
        iter(t.tbl.ConstGet()) {}

    void First() { iter.First(); }
    void Last() { iter.Last(); }

    void Next() { iter.Next(); }

    bool IsDone() const { return iter.IsDone(); }

    const int& CurrentValue() const {
        return iter.CurrentValue();
    }

    int CurrentKey() const { return iter.CurrentKey(); }

private:

    omiIntTableIntIT iter;
};

typedef cowIntTableIntIT cowIntTableIntSIT;

#endif // cow_IntTableInt_h
