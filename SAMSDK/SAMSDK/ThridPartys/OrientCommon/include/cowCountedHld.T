/* -*- mode: c++ -*- */
#ifndef cowCountedHld_T
#define cowCountedHld_T

#include <assert.h>

// Begin local includes
#include <cowCountedHld.h>


// Delete the referent and counter.
//
template <class Type>
void cowCountedHld<Type>::Delete()
{
    assert(count->References() == 0);
	if (ref)
	{
		delete ref;
	}

    ref = 0;
    delete count, count = 0;
}

// Delete the referent.
//
template <class Type>
void cowCountedHld<Type>::DeleteReferent()
{
    assert(count->References() >= 0);
    delete ref;
}

#endif
