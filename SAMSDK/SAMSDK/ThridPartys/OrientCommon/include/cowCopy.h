/* -*- mode: c++ -*- */
#ifndef cowCopy_h
#define cowCopy_h

// Below are the set of cow_Copy templates. Each provides a Copy method
// which creates a new copy of a value.

// The cow_Direct template simply invokes the copy constructor of the
// target class.
//

// Begin local includes

template <class Type> struct cowDirect
{
    static Type* Copy(const Type &value);
};

// The cow_Virtual template calls the Copy method of the target class.
// This method should be declared virtual, and it should be defined as
// follows, in each target class, including derivatives of that class:
//
// Type* Deriv::Copy() const { return new Deriv(*this); }
//
template <class Type> struct cowVirtual
{
    static Type* Copy(const Type &value);
};

#endif  // #ifdef cow_Copy_h
