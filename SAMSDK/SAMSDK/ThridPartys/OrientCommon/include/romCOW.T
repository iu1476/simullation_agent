/* -*- mode: c++ -*- */
#ifndef romCOW_T
#define romCOW_T

// Begin local includes
#include <romCOW.h>

// This is the COW, Copy-On-Write agent template. It is manages a value
// of the parameter class with selected rom_Copy strategies.
//
template <class Type, class Dup> 
romCOW<Type, Dup>::romCOW(const Type& copy_me)
    : valuePtr(Dup::Copy(copy_me))
{

}


template <class Type, class Dup>
romCOW<Type, Dup>::romCOW(Type* adopt_me)
    : valuePtr(adopt_me)
{

}


template <class Type, class Dup>
Type& romCOW<Type, Dup>::Get()
{
    const Type& ref = valuePtr.GetRef();  // assert HasValue
    if (!valuePtr.Exclusive()) {
        valuePtr = Dup::Copy(ref);
    }
    return *(valuePtr.GetPtr());          // no check necessary
}

#include <romCountedHld.T>
#include <romCopy.T>

#endif
