/* -*- mode: c++ -*- */
#ifndef cowCopy_T
#define cowCopy_T

// Begin Local Includes
#include <cowCopy.h>

// The cow_Direct template simply invokes the copy constructor of the
// target class.
//
template <class Type> 
Type* cowDirect<Type>::Copy(const Type& value) {
    return new Type(value);
}


// The cow_Virtual template calls the Copy method of the target class.
// This method should be declared virtual, and it should be defined as
// follows, in each target class, including derivatives of that class:
//
// Type* Deriv::Copy() const { return new Deriv(*this); }
//
// Note: We cast the return value in order to allow generating a
// cow_Virtual of a derived class which inherits its virtual Copy method
// and, hence, cannot change its return type.
//
template <class Type>
Type* cowVirtual<Type>::Copy(const Type &value) {
    return (Type *)value.Copy();
}


#endif  // #ifdef cowCopy_T
