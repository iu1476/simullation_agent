#ifndef cowIntrusiveCountedHld_h
#define cowIntrusiveCountedHld_h
// Begin local includes
#include <cowCounter.h>

// This class implements intrusively reference counting smart pointer.
// The pointee has to implement two functions: GetCounter() and SetCounter().
// This class is (and must be) layout-compatible with cowCountedHld.
// It is used to implement dbm_PtrAdo which has intrusive ref counting semantics.
//
// ** WARNING **
//      DO NOT USE THIS CLASS. THIS CLASS IS NOT INTENDED FOR GENERAL USE.
// ** WARNING **
//
//
template <class T> class cowIntrusiveCountedHld
{
public:
    ~cowIntrusiveCountedHld();

    cowIntrusiveCountedHld();
    cowIntrusiveCountedHld( T *ptr );
    cowIntrusiveCountedHld( const cowIntrusiveCountedHld &hld );
    void operator = ( cowIntrusiveCountedHld hld );

    void Swap( cowIntrusiveCountedHld &hld );

    // cowCountedHld interface

    T* GetPtr() const { return ref; }
    const T& GetRef() const { return *ref; }

    bool Exclusive() const { return count->References() == 1; }
    bool IsNull()  const  { return ref == 0; }
    bool HasValue() const { return ref != 0; }

    // For consistency with COW interface

    T &Get() { return *ref; }
    const T &ConstGet() const { return *ref; }

protected:

    cowCounter *count;
    T *ref;
};

#define COWINTRUSIVE_HLD_DECL(Type, Name)      \
    typedef cowIntrusiveCountedHld<Type>  Name

#define COWINTRUSIVE_HLD_IMPL(Type, Name)      \
    template class cowIntrusiveCountedHld<Type>;

#endif
