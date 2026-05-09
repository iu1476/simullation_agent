/* -*- mode: c++ -*- */
#ifndef thrGlobalSingletonBase_T
#define thrGlobalSingletonBase_T

#include <assert.h>
#include <string.h>

// Begin local includes

#include <thrThreadingModel.h>
#include <thrGlobalSingletonBase.h>
#include <thrGlobalLock.h>
#include <QMutex>
// End local includes


//-----------------------------------------------------------------
// THREADS IMPLEMENTATION
//-----------------------------------------------------------------
#ifndef HKS_NOTHREADS

// Begin local includes

/*todo
#include <thrThreadPrimitives.h>
*/

// End local includes

template <class Class> Class* thrGlobalSingletonBase<Class>::instance = 0;
template <class Class> QMutex* thrGlobalSingletonBase<Class>::lock = 0;

// Enforce that at most one instance is created.
// The downcast is safe if the class properly inherits from its
// singleton instance. 
//

template <class Class>
Class* thrGlobalSingletonBase<Class>::Instance()
{
    return instance;
}

template <class Class>
thrGlobalSingletonBase<Class>::thrGlobalSingletonBase()
{
    // Note that no locking is required here since the thrGlobalSingleton Instance
    // method has already locked.

    // The singleton behaves in a similar fashion to the regular no-threads singleton. If 
    // the user calls Finalize, he can then create a new instance of the singleton.
    assert(instance == 0);
    instance = (Class*)this;
}

template <class Class>
void thrGlobalSingletonBase<Class>::Finalize() {
    // If Finalize is called in the finalization for the facility, this will only 
    // be called for a single thread. However, on the off chance that Finalize is
    // called by more than one thread, protect this. However, no attempt is made
    // to wait until the last thread deletes. The first one that calls finalize 
    // will succeed in deleting the thread. 

    if (instance)
    {
        // For the purposes of calling the class destructor, the class locks are used.
        LockBase();
        delete instance;
        instance = 0;

        // The order below is important. The global lock must be acquired before the
        // class lock is released. If this is not done another thread could enter
        // the constructor, see the instance was 0, and attempt to create a new set
        // of class locks, before the current locks were destroyed.
        thrGlobalLock& globalLock = thrGlobalLock::Instance();
        globalLock.Lock();
        UnlockBase();

        delete lock;
        lock = 0;
        globalLock.Unlock();
    }
}

template <class Class>
void thrGlobalSingletonBase<Class>::LockBase()
{
    lock->lock();
}

template <class Class>
void thrGlobalSingletonBase<Class>::UnlockBase()
{
    lock->unlock();
}

template <class Class>
void thrGlobalSingletonBase<Class>::CreateSingletonLocks()
{
    thrGlobalLock& globalLock = thrGlobalLock::Instance();
    globalLock.Lock();
    if (lock == 0)
        lock = new QMutex;
    globalLock.Unlock();
}

//-----------------------------------------------------------------
// NOTHREADS IMPLEMENTATION
//-----------------------------------------------------------------
#else // SAM_NOTHREADS

template <class Class> Class* thrGlobalSingletonBase<Class>::instance = 0;

// Enforce that at most one instance is created.
// The downcast is safe if the class properly inherits from its
// singleton instance. 
//
template <class Class>
thrGlobalSingletonBase<Class>::thrGlobalSingletonBase() 
{
    assert(instance == 0);
    instance = (Class*)this;
}

template <class Class>
void thrGlobalSingletonBase<Class>::Finalize() 
{
    delete instance;
    instance = 0;
}


#endif

#endif // thrGlobalSingletonBase_T