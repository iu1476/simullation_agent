/* -*- mode: c++ -*- */
//
// A reference counted pointer template.
//
#ifndef romCountedHld_h
#define romCountedHld_h

// Begin Local Includes
#include <romCounter.h>

template <class Type> class romCountedHld
{
public:
    inline romCountedHld(Type*);
    inline romCountedHld(const romCountedHld<Type>&);
    inline ~romCountedHld();

    Type* GetPtr() const { return ref; }
    inline const Type& GetRef() const; // assert HasValue

    romCountedHld<Type>& operator= (Type* optr);
    inline romCountedHld<Type>& operator= (const romCountedHld<Type>& c);

    bool Exclusive() const { return bool(count->References() == 1); }
    bool IsNull()  const { return bool(ref == 0); }
    bool HasValue() const { return bool(ref != 0); }

    void LowerReference();// drop the reference real easy like.
    void ZeroReference(); // make this thing nice and tidy.

protected:
    void DropReference(); // drop the reference

    romCounter* count;   // pointer to avoid two indirections in dereference
    Type* ref;            // of ref which would occur if used a "holder"

};


// 
// The romCountedHld class adopts a pointer that is passed in and
// will manages this pointer with a reference count.
//
template <class Type>
inline romCountedHld<Type>::romCountedHld(Type* obj)    // adopt pointer
    :   count(new romCounter),  // initialize the counter
        ref(obj)
{

}

//
// The copy constructor makes an additional reference to the referent
// held by the romCountedHld being copied.
//
template <class Type>
inline romCountedHld<Type>::romCountedHld(const romCountedHld<Type>& c)
    :   count(c.count),
        ref(c.ref)
{
    count->Increment();
}

//
// The destructor drops its reference to the referent.
// 
template <class Type>
inline romCountedHld<Type>::~romCountedHld()
{
    DropReference();
}

//
// Lower the reference count but don't delete anything
//
template <class Type>
inline void romCountedHld<Type>::LowerReference()
{
    if (count != 0)
        count->Decrement();
}

//
// set the pointers so this can be deleted
//
template <class Type>
inline void romCountedHld<Type>::ZeroReference()
{
    count = 0;
    ref = 0;
}


//
// Assignment operator between romCountedHlds drops the current referent and
// creates a additional reference to the referent held by the rhs
//
template <class Type>
inline romCountedHld<Type>&
romCountedHld<Type>::operator= (const romCountedHld<Type>& rhs)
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
    romCounter* tempCount = rhs.count;    // temp copies in case
    Type* tempRef = rhs.ref;		   // of self-reference.

    DropReference();           // drop the reference we are holding
    count = tempCount;
    ref = tempRef;

    return *this;
}

// The GetRef method verifies that there is a value. Otherwise, it calls
// romCounter::AbortNoValue, which will abort. This technique minimizes
// the overhead of assert.
//
template <class Type>
inline const Type& romCountedHld<Type>::GetRef() const 
{
#ifndef NDEBUG
    if (ref == 0) romCounter::AbortNoValue();
#endif
    return *ref;
}

#endif