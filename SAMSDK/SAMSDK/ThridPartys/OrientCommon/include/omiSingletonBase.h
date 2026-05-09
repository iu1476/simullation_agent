#ifndef omiSingletonBase_h
#define omiSingletonBase_h

// This file defines an abstract base class template. Do not instantiate
// this template directly. Use either the omi_Singleton derivative, if
// possible, or the omi_SingletonExplicit derivative, if necessary.

// Begin local includes

template <class Class> class omiSingletonBase
{
    static Class* instance;

protected:
    // The constructor enforces that at most one instance is created.
    //
    omiSingletonBase();

    // This Instance method is overridden in the derivative templates,
    // and return type is change from a pointer to a reference.
    //
    static Class* Instance() { return instance; }

public:
    // The Finalize method should be called from within its
    // fac_initialize.C file.
    //
    static void Finalize();
};

#endif /* omi_SingletonBase_h */
