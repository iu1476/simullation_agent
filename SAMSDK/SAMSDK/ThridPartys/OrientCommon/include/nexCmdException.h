/* -*- mode: c++ -*- */
#ifndef nexCmdException_h
#define nexCmdException_h

//
// Includes
//

// Begin local includes

#include <nexCommandException.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

template <class T> class clsAbsTypeAdapter;
template <class T> class clsTypeAdapter;
//
// Class definition
//

template <class P, int Inst>
class nexCmdException : public nexCommandException
{
private:
    P m_Value; // 56, 7; 64, 8

public:

    nexCmdException(const P& value)
        : m_Value(value)
    { }

    virtual ~nexCmdException();

    // Both of these should be specialized
    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    // Provided by .T file
    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    P Value() const { return m_Value; }

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public:

    // Messaging/Database interface
    nexCmdException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

// MACRO for instantiation

#define NEXCMDEXCEPTION_DECL(TYPE, NAME, INST)\
typedef nexCmdException<TYPE, INST> NAME;\
typedef clsTypeAdapter<NAME> NAME ## Adapter

//
// Use this macro in the .C file.
//
// Remember to include cowList.T!
// Remember to include clsTypeAdapter.T!
//
#define NEXCMDEXCEPTION_IMPL(TYPE,NAME,INST)\
template <> typTypeTag NAME::DynTypeId(void) const { return TYP_TIX_ ## NAME; }\
template <> typTypeTag NAME::TypeId(void) { return TYP_TIX_ ## NAME; }\
template class nexCmdException<TYPE,INST>;\
template class clsAbsTypeAdapter<NAME>;\
template class clsTypeAdapter<NAME>


#endif  // #ifdef nexCmdException_h