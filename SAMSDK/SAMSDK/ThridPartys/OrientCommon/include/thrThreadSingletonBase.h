#ifndef thrThreadSingletonBase_h
#define thrThreadSingletonBase_h

#ifdef WIN32

template <class Class> class thrThreadSingletonBase
{
    static int   instanceTlsIndex;
    static int   refCount;

protected:
    // The constructor enforces that at most one instance is created.
    //
    thrThreadSingletonBase();

    // This Instance method is overridden in the derivative templates,
    // and return type is change from a pointer to a reference.
    //
    static Class* Instance();

public:
    // The Finalize method should be called from within its
    // fac_initialize.C file.
    //
    static int Finalize();
};

#else

template <class Class> class thrThreadSingletonBase
{
    static Class* instance;

protected:
    // The constructor enforces that at most one instance is created.
    //
    thrThreadSingletonBase();

    // This Instance method is overridden in the derivative templates,
    // and return type is change from a pointer to a reference.
    //
    static Class* Instance() { return instance; }

public:
    // The Finalize method should be called from within its
    // fac_initialize.C file.
    //
    static int Finalize();
};

#endif

#endif
