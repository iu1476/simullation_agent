/* -*- mode: c++ -*- */
#ifndef omuObjTable_h
#define omuObjTable_h

//
// Includes
//
#include <assert.h>

// Begin local includes

#include <omuBaseTable.h>

//
//
// Forward Declarations
//

template <class T> class omuObjTable;
template <class T> class omuVarray;

//
// Constants
//

//
// Class definition
//


template <class T>
class omuObjTable : public omuBaseTable
{

public:

    omuObjTable();
    omuObjTable(int initialSize, double gr = 2.0);

    // False iff no valid value found.
    bool Get(int i, T** vp) const
    {
        return get(i, (omuPtr*)vp);
    }

    // Fails iff index already has value.
    bool Add(int i, T* v)
    {
        return add(i, (omuPtr)v);
    }

    // Succeeds iff -- do --
    bool Set(int i, T* v)
    {
        return set(i, (omuPtr)v);
    }

    // Fails iff no valid value found.
    bool Remove(int i)
    {
        return remove(i);
    }

    // Tells whether an entry exists.
    bool Exists(int i) const
    {
        return exists(i);
    }

    bool GetEntry(int n, int& i, T*& v) const
    {
        return getEntry(n, i, (omuPtr&)v);
    }

    // True iff non-empty.  You can pass a null ipp to get just
    // the number, and a null vpp to get no values.
    bool GetEntries(int* np, int** ipp, T*** vpp) const
    {
        return getEntries(np, ipp, (omuPtr**)vpp);
    }

    // Get all the indexes.
    void GetKeys(omuVarrayInt* out) const
    {
        getKeys(out);
    }

    // Number of non-null entries.
    int Length(void) const
    {
        return length();
    }

    // False iff was empty to begin with.
    bool ClearAll()
    {
        return clearAll();
    }

    // Returns 0 if invalid.
    const T* operator[](int i) const
    {
        return (const T*)(omuBaseTable::operator[](i));
    }

    // Adds entry if necessary.
    T*& operator[](int i)
    {
        return (T*&)(omuBaseTable::operator[](i));
    }

private:

    // Copy constructor and assignment operator declared private.
    omuObjTable(const omuObjTable<T>&);
    omuObjTable<T>& operator=(const omuObjTable<T>&);
};

#define OMUOBJTABLE_DECL(TYPE,NAME)\
typedef omuObjTable<TYPE> NAME;

#endif  // #ifdef omu_ObjTable_h
