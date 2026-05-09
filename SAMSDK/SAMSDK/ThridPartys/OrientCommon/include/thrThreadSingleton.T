/* -*- mode: c++ -*- */
#ifndef thrThreadSingleton_T
#define thrThreadSingleton_T

#include <assert.h>

// Begin local includes

#include <thrThreadSingleton.h>
//#include <thr_ThrSingletonRegistry.h>

// End local includes

// This Instance implementation validates that the singleton class method
// properly inherits from its singleton instance.
//
template <class Class>
Class& thrThreadSingleton<Class>::Instance() {
    Class* instance = thrThreadSingletonBase<Class>::Instance();
    if (instance == 0) 
	{
		//thrThrSingletonRegistry::Instance().Register(thrThreadSingletonBase<Class>::Finalize);
		instance = new Class;
		assert(instance == thrThreadSingletonBase<Class>::Instance());
		// At this point call is running on one thread. No need to protect.
    }
    return *instance;
}

// Begin local includes
#include <thrThreadSingletonBase.T>
// End local includes

#endif /* thrThreadSingleton_T */
