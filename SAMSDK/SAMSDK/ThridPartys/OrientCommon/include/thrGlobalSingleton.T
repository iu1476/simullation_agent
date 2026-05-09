/* -*- mode: c++ -*- */
#ifndef thrGlobalSingleton_T
#define thrGlobalSingleton_T

#include <stdlib.h>
#include <assert.h>

// Begin local includes

/*todo
#include <thrThreadPrimitives.h>
*/

#include <thrGlobalSingleton.h>

// End local includes

// This Instance implementation validates that the singleton class method
// properly inherits from its singleton instance.
//

template <class Class>
Class& thrGlobalSingleton<Class>::Instance() 
{
	Class* instance = thrGlobalSingletonBase<Class>::Instance();

	if (instance == 0)
	{
		thrGlobalSingletonBase<Class>::CreateSingletonLocks();
		thrGlobalSingletonBase<Class>::LockBase();
		// This may seem a bit odd, but it is possible that another thread 
		// has created the singleton since the initial instance call. Lock
		// the constructor, recheck the Instance, and then create if
		// necessary. This just prevents any need for synchronization on the
		// typical Instance call when the singleton already exists.
		instance = thrGlobalSingletonBase<Class>::Instance();

		if (instance == 0) 
			instance = new Class;

		thrGlobalSingletonBase<Class>::UnlockBase();
	}

	assert(instance == thrGlobalSingletonBase<Class>::Instance());
	if (instance != thrGlobalSingletonBase<Class>::Instance()) 
	{
		abort();
	}

	return *instance;
}

// Begin local includes
#include <thrGlobalSingletonBase.T>
// End local includes

#endif /* thrGlobalSingleton_T */