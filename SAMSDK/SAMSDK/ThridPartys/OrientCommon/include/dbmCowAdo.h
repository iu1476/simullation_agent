/* -*- mode: c++ -*- */
#ifndef dbmCowAdo_h
#define dbmCowAdo_h

// Begin local includes

#include <typTypeTag.h>
#include <clsProxy.h>
#include <clsUid.h>
#include <cowArrayCOW.h>

class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

///
/// dbmCowAdo is a hybrid between a COW and an ADO. The result is an
/// ADO with cow interface (and behavior) instead of the typical 
/// smart pointer interface of the ADO.
///

template <class T, class COW> class dbmCowAdo
{
public:
    // Constructs an empty COW.
    // outlined in case it's used in an array
    dbmCowAdo();

    // outlined in case it's used in an array
    ~dbmCowAdo();

    // This constructor constructs a COW by *COPYING* a value.
    dbmCowAdo( const T& copy_me );

    // This constructor constructs a COW by *ADOPTING* a value.
    dbmCowAdo( T* adopt_me );

    // The ConstGet method returns a const reference to the current value.
    const T& ConstGet() const;

    // The Get method returns a mutable reference to the current value.
    // The reference will be unique among all ADOs and it will
    // receive its own identity.
    T& Get();

    // HasValue() is provided to check whether the held pointer is
    // valid, i.e., non-zero.
    bool HasValue() const {
        return proxy_.HasValue(); }

    // Identical() returns true if the held pointer pointer compares
    // to true with the passed in cow's held pointer
    bool Identical(const dbmCowAdo<T,COW>& other) const {
	return &ConstGet() == &other.ConstGet(); }

    bool IsLoaded() const {return proxy_.IsLoaded(); }

    dbmCowAdo(const clsReadVisitor& rv);
    void DBWrite(const clsWriteVisitor& wv) const;
    static typTypeTag TypeId();
    static void InitializeMetadata(clsClassRegistrar& reg);
    static void* Ctor(clsReadVisitor& rv);
    void NewUid() { m_ClsUid.NewUid(); }

private:
    static const char *DBClassName();

    clsProxy<COW> proxy_;
    clsUid m_ClsUid;
};


//
// Use the ADD variants if Type already has a COW
//
#define DBM_COWADO_DECL_ADD(Type,Name)          \
    CLSPROXY_DECL(Type ## COW, Name ## Proxy); \
    template <> const char *dbmCowAdo<Type,Type ## COW>::DBClassName();\
    typedef dbmCowAdo<Type,Type ## COW> Name

#define DBM_COWADO_IMPL_ADD(Type,Name)                      \
    CLSPROXY_IMPL(Type ## COW,Name ## Proxy);              \
    template <>                                             \
    typTypeTag dbmCowAdo<Type,Type ## COW>::TypeId()      \
    {                                                       \
        return TYP_TIX_ ## Name;                            \
    }                                                       \
    template <>                                             \
    const char *dbmCowAdo<Type,Type ## COW>::DBClassName() \
    {                                                       \
        return #Name;                                       \
    }                                                       \
    template class dbmCowAdo<Type,Type ## COW>;

#define DBM_COWADO2_DECL(Type,Copy,Name)        \
    COWARRAYCOW2_DECL(Type,Copy)               \
    DBM_COWADO_DECL_ADD(Type,Name)

#define DBM_COWADO2_IMPL(Type,Copy,Name)        \
    COWARRAYCOW2_IMPL(Type,Copy)               \
    DBM_COWADO_IMPL_ADD(Type,Name)

#define DBM_COWADO_DECL(Type,Name)              \
    DBM_COWADO2_DECL(Type,cowVirtual,Name)

#define DBM_COWADO_IMPL(Type,Name)              \
    DBM_COWADO2_IMPL(Type,cowVirtual,Name)

#endif  // #ifdef dbm_CowAdo_h
