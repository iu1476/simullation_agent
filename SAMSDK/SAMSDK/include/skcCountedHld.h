/* -*- mode: c++ -*- */
#ifndef skcCountedHld_h
#define skcCountedHld_h

// Begin local includes

#include <cowCountedHld.h>

template <class Type>
class skcCountedHld : public cowCountedHld<Type>
{
public:
    inline skcCountedHld(Type*);
    inline skcCountedHld(const skcCountedHld<Type>&);
    inline skcCountedHld();

    const Type& ConstGet() const { return cowCountedHld<Type>::GetRef(); }

};

template <class Type>
inline skcCountedHld<Type>::skcCountedHld()    // defualt
    :cowCountedHld<Type>(NULL)
{

}

template <class Type>
inline skcCountedHld<Type>::skcCountedHld(Type* obj)    // adopt pointer
    : cowCountedHld<Type>(obj)
{

}

//
// The copy constructor makes an additional reference to the referent
// held by the cow_CountedHld being copied.
//
template <class Type>
inline skcCountedHld<Type>::skcCountedHld(const skcCountedHld<Type>& c)
    :cowCountedHld<Type>(c)
{

}

#define SKCCOUNTEDHLD_DECL(TYPE, NAME)\
typedef skcCountedHld<TYPE> NAME;


#define SKCCOUNTEDHLD_IMPL(TYPE, NAME)\
template class cowCountedHld<TYPE>;\
template class skcCountedHld<TYPE>;

#endif