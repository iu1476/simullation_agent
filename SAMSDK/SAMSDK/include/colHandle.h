#ifndef colHandle_h
#define colHandle_h

// Includes
#include <assert.h>
#include <stddef.h>

// Begin local includes
#include <colShared.h>

class pntPrettyPrint;
class bioIfilter;
class bioOfilter;

template <class Type> class colHandle
{
public:
//
// Constructors, destructor
//
    inline colHandle();			// Empty constructor
    inline colHandle(Type* optr);		// construct hdl from ptr
    inline colHandle(Type& obj);		// construct hdl from obj
    inline colHandle(const colHandle<Type>& h); // copy constructor
  
    inline ~colHandle();			// destructor
  
//
// Operators
//
    // pointer dereference
    inline Type* operator-> () const;		// dereference
  
    // object dereference - my addition -umn
    inline Type& operator* () const;

    inline colHandle<Type>& operator= (Type* optr); // assign another ptr
    inline colHandle<Type>& operator= (const colHandle<Type>& h); // to hdl
  
    inline operator Type*() const;		// automatic conversion to ptr



    // more additions of mine -umn

    // Test if pointer is *not* set.
    inline bool operator ! () const;

    // Test if point has value
    inline bool HasValue() const;

    // this one is too risky for now; so comment out
//    operator bool () const;

    inline bool operator == (const colHandle<Type>& h2) const;
    inline bool operator != (const colHandle<Type>& h2) const;
    inline bool operator <= (const colHandle<Type>& h2) const;

//
// Friends
//

    // in colHandlePers.C
    friend pntPrettyPrint& operator<<(pntPrettyPrint &pp, 
				       const colHandle<Type> &h);
    friend bioOfilter&     operator<<(bioOfilter &ofilt, 
				       const colHandle<Type> &h);

    friend bioIfilter&     operator>>(bioIfilter &ifilt, 
				       colHandle<Type> &h);

private:
    Type* rep;					// pointer to shared obj
};

//
// Forward decls for trep
//


template <class Type>
pntPrettyPrint& operator<<(pntPrettyPrint &pp, 
			    const colHandle<Type> &h);
template <class Type>
bioOfilter&     operator<<(bioOfilter &ofilt, 
			    const colHandle<Type> &h);

template <class Type>
bioIfilter&     operator>>(bioIfilter &ifilt, 
			    colHandle<Type> &h);



// Handle() -- Empty constructor
// Input:             ptr
// Output:            None

template <class Type>
inline colHandle<Type>::colHandle()
    : rep(0)
{ }					// pointer is NULL

// Handle() -- Default constructor from a pointer to object, inc count.
// Input:             ptr
// Output:            None

template <class Type>
inline colHandle<Type>::colHandle(Type* optr) 
    : rep(optr)
{
    colShared::reference(this->rep);		// inc count on shared obj
}

// Handle() -- Constructor from an object, inc count.
// Input:             reference
// Output:            None

template <class Type>
inline colHandle<Type>::colHandle(Type& obj) 
    : rep(&obj)
{
    obj.reference();				// inc count on shared obj
}

// Handle (handle&) -- Copy constructor from another handle
// Input:             handle to be copied
// Output:            None

template <class Type>
inline colHandle<Type>::colHandle(const colHandle<Type>& h) 
    : rep(h.rep)
{
    colShared::reference(this->rep);		// inc count on shared obj
}

// ~Handle  -- Destructor for Handle class, dec count and free object.
// Input:              None
// Output:             None

template <class Type>
inline colHandle<Type>::~colHandle()
{
    if (colShared::dereference(this->rep) == 0)	
	delete rep;				// dec count on obj & delete
}

// operator-> -- Dereference overloaded, to make handle look like pointer.
// Input:              None
// Output:             pointer to object.

template <class Type>
inline Type* colHandle<Type>::operator->() const
{
    return this->rep;				
}


// operator= -- Assignment to another pointer, check for aliasing.
// Input:              pointer to object
// Output:             handle on lhs of =

template <class Type>
inline colHandle<Type>& colHandle<Type>::operator=(Type* optr)
{
    if (this->rep != optr)			// aliasing -> premature delete
    {
	if (colShared::dereference(this->rep) == 0)
	    delete this->rep;			// dec count on old obj & delete
	this->rep = optr;
	colShared::reference(this->rep);	// inc count on shared obj
    }
    return *this;
}



// operator= -- Assignment to another handle
// Input:              handle on rhs of =
// Output:             handle on lhs of =

template <class Type>
inline colHandle<Type>& 
colHandle<Type>::operator=(const colHandle<Type>& h)
{
    if (this->rep != h.rep)			// aliasing cause premature delete
    {
	if (colShared::dereference(this->rep) == 0)
	    delete this->rep;			// dec count on old obj & delete
	this->rep = h.rep;
	colShared::reference(this->rep);	// inc count on shared obj
    }
    return *this;
}

// operator Type*  -- Automatic conversion to pointer
//                     Be careful not to store and delete ptrs outside of handles.
// Input:              handle to object
// Output:             pointer to object

template <class Type> 
inline colHandle<Type>::operator Type* () const
{
    return this->rep;
}


// operator *      -- Automatic conversion to reference
// Input:              handle to object
// Output:             reference to object

template <class Type> 
inline Type&
colHandle<Type>::operator * () const
{
    assert(this->rep != 0);
    return *(this->rep);
}

// operator !      -- Is poiter set?
// Input:              handle to object
// Output:             bool

template <class Type> 
inline bool
colHandle<Type>::operator ! () const
{
    return ! this->rep;
}

// HasValue        -- Is pointer set?
// Input:              handle to object
// Output:             bool

template <class Type> 
inline bool
colHandle<Type>::HasValue() const
{
    return (this->rep!= 0);
}

// Operator== -- Overload comparison operators for handles. Compare pointers.
// Input:             handles 
// Ouput:             bool

template <class Type>
inline bool colHandle<Type>::operator == (
    const colHandle<Type>& h2
) const
{
    return rep == h2.rep;
}

// Operator!= -- Overload comparison operators for handles. Compare pointers.
// Input:             handles 
// Ouput:             bool

template <class Type>
inline bool colHandle<Type>::operator != (
    const colHandle<Type>& h2
) const
{
    return rep != h2.rep;
}

// Operator<= -- Overload comparison operators for handles. Compare pointers.
// Input:             handles 
// Ouput:             bool

template <class Type>
inline bool colHandle<Type>::operator <= (
    const colHandle<Type>& h2
) const
{
    return rep <= h2.rep;
}


#endif						// colHandle_h

