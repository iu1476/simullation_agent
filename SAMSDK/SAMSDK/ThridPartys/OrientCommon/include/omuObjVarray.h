/* -*- mode: c++ -*- */

#ifndef omuObjVarray_h
#define omuObjVarray_h

//
// Forward Declarations
//

template <class T>
class omuObjVarray;

//
// Includes
//
#include <assert.h>

// Begin local includes

#include <omuBaseVarray.h>

//
// Constants
//

//
// Class definition
//

template <class T>
class omuObjVarray : public omuBaseVarray
{
public:

    omuObjVarray();
    omuObjVarray(uint initialSize, double gr = 2.0);

    // Remove(Length-1); return voidValue_ if empty    
    T* Pop()
    {
        return (T*)pop();
    }

    // False iff no valid value found.
    bool Get(uint i, T** vp) const
    {
        return get(i, (omuPtr*)vp);
    }

    // Succeeds iff -- do --
    bool Set(uint i, T* v)
    {
        return set(i, (omuPtr)v);
    }

    // Add one past end
    bool Add(T* v)
    {
        return add((omuPtr)v);
    }

    // Subsequent elements shifted up
    bool Insert(uint i, T* v)
    {
        return insert(i, (omuPtr)v);
    }

    // Fails iff no valid value found.
    bool Remove(uint i, T** vp = 0)
    {
        return remove(i, (omuPtr*)vp);
    }

    // 0 when empty
    uint Length() const
    {
        return length();
    }

    // Length becomes 0
    void ClearAll()
    {
        clearAll();
    }

    // Return Length() on failure.
    uint FindFirst(const T*& v) const
    {
        return findFirst((const omuPtr&)v);
    }

    // Return Length() on failure.
    uint FindLast(const T*& v) const
    {
        return findLast((const omuPtr&)v);
    }

    // Caller must delete array afterwards
    T* GetAll() const
    {
        return (T*)getAll();
    }

    // Add if necessary
    T*& operator[](uint i)
    {
        return (T*&)(omuBaseVarray::operator[](i));
    }

    // Return voidvalue if invalid
    const T* operator[](uint i) const
    {
        return (const T*)(omuBaseVarray::operator[](i));
    }


private:

    // Copy constructor and assignment operator declared private.
    omuObjVarray(const omuObjVarray<T>&);
    omuObjVarray<T>& operator=(const omuObjVarray<T>&);
};

#define OMUOBJVARRAY_DECL(TYPE, NAME)\
typedef omuObjVarray<TYPE> NAME;

#endif  // #ifdef omu_ObjVarray_h
