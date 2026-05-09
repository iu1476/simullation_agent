#ifndef thrGlobalSingletonBase_h
#define thrGlobalSingletonBase_h

// Begin local includes

#include <thrThreadingModel.h>

// This file defines an abstract base class template. Do not instantiate
// this template directly. Use either the thrGlobalSingleton derivative.


//---------------------------------------------------------------------
// THREADS IMPLEMENTATION
//---------------------------------------------------------------------
#ifndef SAM_NOTHREADS

class QMutex;

template <class Class> class thrGlobalSingletonBase
{
    static Class* instance;
    static QMutex*  lock;
     
protected:
    // The constructor enforces that at most one instance is created.
    //
    thrGlobalSingletonBase();
    
    // This Instance method is overridden in the derivative templates,
    // and return type is change from a pointer to a reference.
    //
    static Class* Instance();
    static void CreateSingletonLocks();
    
public:
    // The Finalize method should be called from within its
    // fac_initialize.C file.
    static void Finalize();
    static void LockBase();
    static void UnlockBase();
};

//-----------------------------------------------------------------
// NOTHREADS IMPLEMENTATION
//-----------------------------------------------------------------
#else //  SAM_NOTHREADS

// The following is for machines with no threads. This is provided
// to avoid forcing if def's for all threaded code. This singleton
// will behave like an omi_Singleton.

template <class Class> class thrGlobalSingletonBase  : public mem_AllocationOperators
{
    static Class* instance;

protected:
    // The constructor enforces that at most one instance is created.
    //
    thrGlobalSingletonBase();
    
    // This Instance method is overridden in the derivative templates,
    // and return type is change from a pointer to a reference.
    //
    static Class* Instance() { return instance; }
    static void CreateSingletonLocks() { }
    
public:
    // The Finalize method should be called from within its
    // fac_initialize.C file.
    //
    static void Finalize();
    static void LockBase()   { }
    static void UnlockBase() { }
};

#endif

#endif /* thrGlobalSingletonBase_h */
