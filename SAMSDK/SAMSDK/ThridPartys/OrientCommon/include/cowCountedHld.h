/* -*- mode: c++ -*- */
//
// A reference counted pointer template.
//
#ifndef cowCountedHld_h
#define cowCountedHld_h

// Begin Local Includes
#include <qglobal.h>
#include <cowCounter.h>

template <class Type> class cowCountedHld
{

 public:
    inline cowCountedHld();
    inline cowCountedHld(Type *);
    inline cowCountedHld(const cowCountedHld<Type> &);
    inline ~cowCountedHld();

    Type* GetPtr() const {return ref;}
    const Type& GetRef() const {return *ref;}
    const Type& ConstGet() const {return *ref;}

    inline cowCountedHld<Type>& operator= (Type* optr); 
    inline cowCountedHld<Type>& operator= (const cowCountedHld<Type> &c);

    bool Exclusive() const { return bool(count->References() == 1); }
    bool IsNull()  const  { return bool(ref == 0); }
    bool HasValue() const { return bool(ref != 0); }

 protected:
    void Delete(); // delete referent and counter
    void DeleteReferent(); // delete referent only
    inline void DropReference(); // drop the reference

    cowCounter *count;   // pointer to avoid two indirections in dereference
    Type *ref;            // of ref which would occur if used a "holder"

};

// 
// The cow_CountedHld class adopts a pointer that is passed in and
// will manages this pointer with a reference count.
//
template <class Type>
inline cowCountedHld<Type>::cowCountedHld()
:
    count(new cowCounter),  // initialize the counter
    ref(NULL)
{}


// 
// The cow_CountedHld class adopts a pointer that is passed in and
// will manages this pointer with a reference count.
//
template <class Type>
inline cowCountedHld<Type>::cowCountedHld(Type *obj)    // adopt pointer
:
    count(new cowCounter),  // initialize the counter
    ref(obj)
{}

//
// The copy constructor makes an additional reference to the referent
// held by the cow_CountedHld being copied.
//
template <class Type>
inline cowCountedHld<Type>::cowCountedHld(const cowCountedHld<Type>& c)
:
    count(c.count),
    ref(c.ref)
{
    count->Increment();
}

//
// The destructor drops its reference to the referent.
// 
template <class Type>
inline cowCountedHld<Type>::~cowCountedHld()
{
    DropReference();
}

//
// Assignment of a Type* to a cow_CountedHld will drop the reference the
// referent which it is currently holding, and create a reference to the
// new target.
//
template <class Type>
inline
cowCountedHld<Type>& cowCountedHld<Type>::operator= (Type* rsh)
{
    // if we are the only ones using the counter
    if( count->References() == 1 )
    {
        // delete the referent
        DeleteReferent();
    }
    // else, (the counter is also in use by someone else)
    else
    {
        // Detach us from the current counter
        count->Decrement();
        // create a new counter
        count = new cowCounter;
    }

    ref = rsh;

    return *this;
}

//
// Assignment operator between cow_CountedHlds drops the current referent and
// creates a additional reference to the referent held by the rhs
//
template <class Type>
inline cowCountedHld<Type>& 
cowCountedHld<Type>::operator= (const cowCountedHld<Type> &rhs)
{
    // IMPORTANT:
    // The rhs is copied to temp variables in order to avoid problems with
    // self assignment, or any assignment which could cause the rhs to be
    // deleted.  We need a copy to: 1) prevent DropReference from deleting
    // the referent (i.e., increment the ref count) and 2) since the rsh is
    // passed by reference, DropReference would cause the rsh holder to be
    // deleted causing free memory reads on the count = rsh.count operations.

    // We used to only increment the ref count on rsh to prevent case 1)
    // above, but with that technique we ran into a Free Memory Read when
    // doing operations like this node = node.next (e.g., list.Remove()).

    rhs.count->Increment();                // hold a reference.
    cowCounter *tempCount = rhs.count;    // temp copies in case
    Type *tempRef = rhs.ref;               // of self-reference.

    DropReference();           // drop the reference we are holding
    count = tempCount;
    ref = tempRef;

    return *this;
}

// The DropReference decrements the reference counter and calls the
// out-of-line Delete method if and only if the the referent and counter
// should be deleted. This technique maximizes performance when no
// deletion is performed with minimal code bloat.
//
template <class Type>
inline void cowCountedHld<Type>::DropReference()
{
    if (count->Decrement())
        Delete();
}

//
// The COWCOUNTEDHLD_DECL declares a cow_CountedHld. You choose the NAME.
//
#define COWCOUNTEDHLD_DECL(TYPE, NAME)\
typedef cowCountedHld<TYPE> NAME;

#define COWCOUNTEDHLD_IMPL(TYPE, NAME)\
template class cowCountedHld<TYPE>;

#endif
