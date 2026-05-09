/* -*- mode: c++ -*- */
#ifndef romCopy_T
#define romCopy_T

#include <cowCopy.h>

template <class Type> 
Type* romDirect<Type>::Copy(const Type& value)
{
    return new Type(value);
}

template <class Type>
Type* romVirtual<Type>::Copy(const Type& value)
{
    return (Type*)value.Copy();
}

#endif // !romCopy_T
