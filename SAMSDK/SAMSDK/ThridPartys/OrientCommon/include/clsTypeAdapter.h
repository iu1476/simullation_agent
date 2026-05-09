#ifndef clsTypeAdapter_h
#define clsTypeAdapter_h

// Begin local includes

#include <typTypeTag.h>
#include <clsClassMetadata.h>
// End local includes

// Forward declarations
class clsWriteVisitor;
class clsReadVisitor;

template <class T>
class clsAbsTypeAdapter: public clsClassMetadata
{
public:
    clsAbsTypeAdapter(
        const QString& name,
        int version = 1,
        typTypeTag bcid = typNONE
        );

    // Overrides for virtual functions
    void DBWrite( const void *ptr, const clsWriteVisitor &wv ) const;
    void Delete( void *ptr ) const;
};

template <class T>
class clsTypeAdapter
    : public clsAbsTypeAdapter<T>
{
public:
    clsTypeAdapter(
        const QString& name,
        int version = 1,
        typTypeTag bcid = typNONE
        );

    // Overrides for virtual functions
    void* Ctor( const clsReadVisitor& rv ) const;
};


#define CLSABSTYPEADAPTER_DECL(TYPE,NAME)     \
    typedef clsAbsTypeAdapter<TYPE> NAME

#define CLSABSTYPEADAPTER_IMPL(TYPE,NAME)     \
    CLSABSTYPEADAPTER_DECL(TYPE,NAME);        \
    template class clsAbsTypeAdapter<TYPE>;

#define CLSTYPEADAPTER_DECL(TYPE,NAME)         \
    typedef clsTypeAdapter<TYPE> NAME

#define CLSTYPEADAPTER_IMPL(TYPE,NAME)         \
    CLSTYPEADAPTER_DECL(TYPE,NAME);            \
    template class clsAbsTypeAdapter<TYPE>;    \
    template class clsTypeAdapter<TYPE>;

#endif  // #ifdef clsTypeAdapter_h
