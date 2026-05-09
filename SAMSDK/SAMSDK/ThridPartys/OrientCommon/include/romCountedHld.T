/* -*- mode: c++ -*- */
#ifndef romCountedHld_T
#define romCountedHld_T

// Begin local includes
#include <romCountedHld.h>

// Drop the reference held by this CountedHld. If this object was the
// only holder of the reference, delete the referent and counter.
//
template <class Type>
void romCountedHld<Type>::DropReference()
{
    if (count != 0 && count->Decrement() == 0) {
#if defined(ROM_COPY_BUILTIN)
        mem_Free(ref);
#else
	delete ref;
#endif
        ref = 0;
	delete count, count = 0;
    }
}

//
// Assignment of a Type* to a romCountedHld will drop the reference the
// referent which it is currently holding, and create a reference to the
// new target.
//
template <class Type>
romCountedHld<Type>& romCountedHld<Type>::operator= (Type* rsh)
{
	// if we are the only ones using the counter
	if( count->References() == 1 )
        {
            // delete the memory that we refer to
            // (don't bother setting the ref to NULL because we will
            // establish it's value bellow)
#if defined(ROM_COPY_BUILTIN)
            mem_Free(ref);
#else
            delete ref;
#endif
        }

	// else, (the counter is also in use by someone else)
	else
		{
		// Detach us from the current counter
		count->Decrement();
		
		// create a new counter
		count = new romCounter;
		}

    ref = rsh;

    return *this;
}

#endif
