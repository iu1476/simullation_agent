/* -*- mode: c++ -*- */
#ifndef omuxoObjTable_h
#define omuxoObjTable_h
// Begin local includes

#include <omuObjTable.h>
#include <clsUid.h>
#include <typTypeTag.h>

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// This class is basically an omuObjTable with DDB persistence.
// Naming convention comes from the cls containers.
//
template <class T>
class omuxoObjTable : public omuObjTable<T>
{
public:

    omuxoObjTable();
    omuxoObjTable(uint initialSize, double gr = 2.0);

    // These constructors should be used when writing temporary objects, that have
    // their UIDs stored in the owner class.
    omuxoObjTable(const clsUid& externalUid, const clsUid& externalTableUid);
    omuxoObjTable(const clsUid& externalUid, const clsUid& externalTableUid, uint initialSize, double gr = 2.0);

    ~omuxoObjTable();

private:
    // Copy constructor and assignment operator declared private.
    omuxoObjTable(const omuxoObjTable<T>&);
    omuxoObjTable<T>& operator=(const omuxoObjTable<T>&);

public:
    // messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public:
    // Messaging/Database interface
    omuxoObjTable(const clsReadVisitor&, clsUid* externalUid = 0, clsUid* externalTableUid = 0);
    void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    void DBWriteTable(const clsWriteVisitor&) const;
    void DBReadTable(const clsReadVisitor&);
    static const char* DBClassName();
    clsUid m_ClsUid;
    clsUid m_TableClsUid;

    clsUid* m_ExternalUid;
    clsUid* m_ExternalTableUid;
};

#define OMUxoOBJTABLE_DECL(TYPE, NAME)\
    typedef omuxoObjTable<TYPE> NAME

#define OMUxoOBJTABLE_IMPL(TYPE, NAME)                                 \
    template <> const char *omuxoObjTable<TYPE>::DBClassName() { return #NAME; } \
    template <> typTypeTag omuxoObjTable<TYPE>::TypeId() { return TYP_TIX_ ## NAME; } \
    template class omuObjTable<TYPE>;                                  \
    template class omuxoObjTable<TYPE>;                                \

#endif  // #ifdef omuxoObjTable_h