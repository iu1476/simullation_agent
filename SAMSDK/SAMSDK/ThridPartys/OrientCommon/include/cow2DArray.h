/* -*- mode: c++ -*- */
#ifndef cow2DArray_h
#define cow2DArray_h

//
// Begin Local Includes
//
#include <cowCOW.h>
//
// Forward Declarations
//
//
// Class definition
//
template <class Type> struct cow2DArrayRep
{
    int rows;
    int cols;
    Type* array;

    cow2DArrayRep(int r, int c);
    cow2DArrayRep(const cow2DArrayRep<Type>&);
    cow2DArrayRep<Type>& operator=(const cow2DArrayRep<Type>&);
    ~cow2DArrayRep();
};


template <class Type> class cow2DArray
{
public:
    //
    // 2DArrayMatix Constructor, creates a matrix, with r x c rows and columns
    // this is fixed at the construction and cannot be extended.
    // 
    // This version of the contructor does not take a default argument,
    // if this instantiation is over a primitive type (int, float) then the
    // value of the ements in the Matrix are undefined (use next constructor
    // if you want them initialized) if the instantiation is over a class,
    // then the default constructor is called for each element.
    //
    cow2DArray(int r, int c);
    //
    // 2DArrayMatix Constructor, creates a matrix, with r x c rows and columns
    // this is fixed at the construction and cannot be extended.
    // 
    // This version of the contructor does take a default argument,
    // if this instantiation is over a primitive type (int, float) then the
    // value of the ements in the 2dArray are initialized to the default
    // value. If the instantiation is over a class,
    // then the default constructor is called for each element, then the
    // default value is assigned to each element.
    //
    cow2DArray(int r, int c, const Type& def);

    inline const Type& ConstGet(int r, int c) const;
    inline Type& Get(int r, int c);
    inline int Rows() const;
    inline int Cols() const;

private:
    typedef cowCOW<cow2DArrayRep<Type>, cowDirect<cow2DArrayRep<Type> > > RepCOW;
    RepCOW rep;
};


//
// Inlines
//


template <class Type>
inline
const Type&
cow2DArray<Type>::ConstGet(int r, int c) const
{
    return rep.ConstGet().array[r * rep.ConstGet().cols + c];
}

template <class Type>
inline
Type&
cow2DArray<Type>::Get(int r, int c)
{
    return rep.Get().array[r * rep.ConstGet().cols + c];
}


template <class Type>
inline
int cow2DArray<Type>::Rows() const
{
    return rep.ConstGet().rows;
}

template <class Type>
inline
int cow2DArray<Type>::Cols() const
{
    return rep.ConstGet().cols;
}


//
// Instantiation macros.
//
#define COW2DARRAY_DECL(TYPE,NAME)\
typedef cow2DArrayRep<TYPE> NAME ## Rep;\
COWCOW_DECL(NAME ## Rep);\
typedef cow2DArray<TYPE> NAME;

//
// These macros go in the .C file.
//
// Remember to include cow2DArray.T!
//
#define COW2DARRAY_IMPL(TYPE,NAME)\
template class cow2DArrayRep<TYPE>;\
COWCOW_IMPL(NAME ## Rep);\
template class cow2DArray<TYPE>;


#endif  // #ifdef cow_2DArray_h
