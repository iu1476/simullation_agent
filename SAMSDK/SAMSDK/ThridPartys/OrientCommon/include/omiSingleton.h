#ifndef omiSingleton_h
#define omiSingleton_h

// Begin local includes
#include <omiSingletonBase.h>

template <class Class>
class omiSingleton : public omiSingletonBase<Class> {
public:
    // This Instance method constructs an object on demand. It must be
    // out-of-line to avoid the need to export the static data member.
    //
    static Class& Instance();
};

#define OMISINGLETON(Class) \
template class omiSingletonBase<Class>; \
template class omiSingleton<Class>

#endif /* omi_Singleton_h */
