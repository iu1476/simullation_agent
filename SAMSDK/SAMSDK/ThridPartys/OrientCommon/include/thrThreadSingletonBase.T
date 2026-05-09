#ifndef thrThreadSingletonBase_T
#define thrThreadSingletonBase_T

#include <thrThreadSingletonBase.h>
#include <thrGlobalLock.h>

#ifdef WIN32
#include <qt_windows.h>

template <class Class> int thrThreadSingletonBase<Class>::instanceTlsIndex = 0;
template <class Class> int thrThreadSingletonBase<Class>::refCount = 0;

//-----------------------------------------------------------------
// WINDOWS THREADS IMPLEMENTATION
//-----------------------------------------------------------------
template <class Class>
thrThreadSingletonBase<Class>::thrThreadSingletonBase() {
    // The first thread in should initialize the instanceTlsIndex. This operation 
    // is protected by the global lock. Note that the instanceTlsIndex variable must be 
    // made non-zero only AFTER all other initialization is complete. As we do not
    // want to put a lock in the Instance call, it is assumed that once the instanceTlsIndex
    // is made non-zero, it is ready for reading by all threads.
    // Note that instanceTlsIndex may not be 0 if another thread has already initialized it.    
    // As nothing done here requires anything outside the class, use of the GlobalLock cannot
    // cause a deadlock.

    thrGlobalLock& globalLock = thrGlobalLock::Instance();
    globalLock.Lock();
    if (refCount == 0)
	    instanceTlsIndex = TlsAlloc();
    refCount++;
    globalLock.Unlock();

    // Now that the key is set up, check that this particular thread does not have
    // a class instance associated with the instanceKey. Windows documentation states
    // storage slot is initialized to NULL for each thread, so following check is valid.
    assert(TlsGetValue(instanceTlsIndex) == NULL);
    TlsSetValue(instanceTlsIndex, static_cast<Class*>(this));
}

template <class Class>
int thrThreadSingletonBase<Class>::Finalize() 
{
    int retVal = 0;
    
    if (refCount)
    {
	    LPVOID instancePtr = TlsGetValue(instanceTlsIndex);
	    Class* instance    = static_cast<Class*>(instancePtr);
	    if (instance)
	    {
	        retVal = 1;
	        delete instance;
	    }
	    TlsSetValue(instanceTlsIndex, 0);

	    thrGlobalLock& globalLock = thrGlobalLock::Instance();
	    globalLock.Lock();
        if( retVal) refCount--;
	    if (refCount == 0)
	    {
	        TlsFree(instanceTlsIndex);
	        instanceTlsIndex = -1;
	    }
	    globalLock.Unlock();
    }
    return retVal;
}

template <class Class>
Class* thrThreadSingletonBase<Class>::Instance()
{
    if (refCount > 0)
    {
        LPVOID instancePtr = TlsGetValue(instanceTlsIndex);
        Class* instance    = static_cast<Class*>(instancePtr);
        return instance;
    }
    else
	    return 0;
}
#else

template <class Class> Class* thrThreadSingletonBase<Class>::instance = 0;

// Enforce that at most one instance is created.
// The downcast is safe if the class properly inherits from its
// singleton instance.
//
template <class Class>
thrThreadSingletonBase<Class>::thrThreadSingletonBase() {
    assert(instance == 0);
    instance = (Class*) this;
}

template <class Class>
int thrThreadSingletonBase<Class>::Finalize() {
    int retVal = 0;
    if (instance)
    {
        retVal = 1;
        delete instance;
    }
    instance = 0;

    return retVal;
}

#endif
#endif
