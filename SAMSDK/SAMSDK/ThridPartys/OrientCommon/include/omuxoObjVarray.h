/* -*- mode: c++ -*- */
#ifndef omuxoObjVarray_h
#define omuxoObjVarray_h
// Begin local includes

#include <omuObjVarray.h>
#include <clsUid.h>
#include <typTypeTag.h>

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// This class is basically an omuObjVarray with persistence.
// Naming convention comes from the cls containers.
//
template <class T>
class omuxoObjVarray : public omuObjVarray<T>
{
public:

    omuxoObjVarray();
    omuxoObjVarray(uint initialSize, double gr = 2.0);

    // These constructors should be used when writing temporary objects, that have
    // their UIDs stored in the owner class.
    omuxoObjVarray(const clsUid& externalUid, const clsUid& externalDataUid);
    omuxoObjVarray(const clsUid& externalUid, const clsUid& externalDataUid, uint initialSize, double gr = 2.0);

    ~omuxoObjVarray();

private:
    // Copy constructor and assignment operator declared private.
    omuxoObjVarray(const omuxoObjVarray<T>&);
    omuxoObjVarray<T>& operator=(const omuxoObjVarray<T>&);

public:
    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public:
    // Messaging/Database interface
    omuxoObjVarray(const clsReadVisitor&, clsUid* externalUid = 0, clsUid* externalDataUid = 0);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    void DBWriteData(const clsWriteVisitor&) const;
    void DBReadData(const clsReadVisitor&);
    static const char* DBClassName();

    clsUid m_ClsUid;
    clsUid m_DataClsUid;

    clsUid* m_ExternalUid;
    clsUid* m_ExternalDataUid;
};

#define OMUxoOBJVARRAY_DECL(TYPE, NAME)\
    typedef omuxoObjVarray<TYPE> NAME

#define OMUxoOBJVARRAY_IMPL(TYPE, NAME)                                \
    template <> const char *omuxoObjVarray<TYPE>::DBClassName() { return #NAME; } \
    template <> typTypeTag omuxoObjVarray<TYPE>::TypeId() { return TYP_TIX_ ## NAME; } \
    template class omuObjVarray<TYPE>;                                 \
    template class omuxoObjVarray<TYPE>;                               \
    template class clsAbsTypeAdapter<NAME>;                            \
    template class clsTypeAdapter<NAME>

#endif  // #ifdef omuxoObjVarray_h