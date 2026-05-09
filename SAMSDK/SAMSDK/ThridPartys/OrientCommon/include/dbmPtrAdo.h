/* -*- mode: c++ -*- */
#ifndef dbmPtrAdo_h
#define dbmPtrAdo_h

// Begin local includes

#include <typTypeTag.h>
#include <clsProxy.h>
#include <clsUid.h>
#include <clsIntCOW.h>
#include <cowIntrusiveCountedHld.h>

class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

template <class T> class dbmPtrAdo
{
public:
    // outlined in case it's used in an array
    dbmPtrAdo();

    // outlined in case it's used in an array
    ~dbmPtrAdo();

    // Existing pointer, may or may not have an ADO pointer already.
    // It is allowed to initialize unrelated ADO pointers with
    // pointers to the same object.
    dbmPtrAdo(T* adopt_me);

    // The pointer may or may not have an ADO pointer already.
    void operator = (T* adopt_me);

    T& operator*() const {
        return *proxy_.ConstGet().GetPtr();
    }

    T* operator->() const {
        return proxy_.ConstGet().GetPtr();
    }

    operator T* () const {
        return proxy_.ConstGet().GetPtr();
    }

    bool HasValue() const {
        return proxy_.HasValue();
    }

    bool IsLoaded() const {
        return proxy_.IsLoaded();
    }

    // DDB persistence

        // an object from a DDB
    dbmPtrAdo(const clsReadVisitor& rv);
    void DBWrite(const clsWriteVisitor& wv) const;
    static typTypeTag TypeId();
    static void InitializeMetadata(clsClassRegistrar& reg);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);

private:
    static const char* DBClassName();

    typedef cowIntrusiveCountedHld<T> COW;

    clsProxy<COW> proxy_;
    clsUid m_ClsUid;
};


#define DBMPTRADO_DECL(Type,Name)                  \
    COWINTRUSIVE_HLD_DECL(Type, Type ## IntrHld);  \
    CLSPROXY_DECL(Type ## IntrHld, Name ## Proxy); \
    typedef dbmPtrAdo<Type> Name;                  \
    COWCOUNTEDHLD_DECL(Name, Name ## Hld)

#define DBMPTRADO_IMPL(Type,Name)                  \
    COWINTRUSIVE_HLD_IMPL(Type, Type ## IntrHld);  \
    CLSPROXY_IMPL(Type ## IntrHld,Name ## Proxy);  \
    typedef dbmPtrAdo<Type> Name;                  \
    COWCOUNTEDHLD_IMPL(Name, Name ## Hld);         \
    template <>                                     \
    typTypeTag dbmPtrAdo<Type>::TypeId()          \
    {                                               \
        return TYP_TIX_ ## Name;                    \
    }                                               \
    template <>                                     \
    const char *dbmPtrAdo<Type>::DBClassName()     \
    {                                               \
        return #Name;                               \
    }                                               \
    template class dbmPtrAdo<Type>;



#endif  // #ifdef dbmPtrAdo_h