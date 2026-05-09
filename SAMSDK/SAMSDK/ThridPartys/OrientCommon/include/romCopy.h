/* -*- mode: c++ -*- */
#ifndef romCopy_h
#define romCopy_h

// Begin local includes

// Below are the set of romCopy templates. Each provides a Copy method
// which creates a new copy of a value.

// The romDirect template simply invokes the copy constructor of the
// target class.
//
template <class Type> struct romDirect
{
    static Type* Copy(const Type& value);
};

// The romVirtual template calls the Copy method of the target class.
// This method should be declared virtual, and it should be defined as
// follows, in each target class, including derivatives of that class:
//
// Type* Deriv::Copy() const { return new Deriv(*this); }
//
template <class Type> struct romVirtual
{
    static Type* Copy(const Type& value);
};

#endif  // #ifdef romCopy_h
