/* -*- mode: c++ -*- */
#ifndef nexPrimException_h
#define nexPrimException_h

//
// Includes
//

// Begin local includes

#include <nexException.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


//
// Class definition
//

template <class P, int Inst>
class nexPrimException : public nexException
{
private:
    P m_Value;

public:

    nexPrimException(const P &value)
	: m_Value(value)
    { }

    virtual ~nexPrimException();

    // This should be specialized
    virtual QString AsString() const;

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    P Value() const { return m_Value; }

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public:

    // Messaging/Database interface
    nexPrimException( const clsReadVisitor & );
    virtual void DBWrite( const clsWriteVisitor & ) const;
    static void InitializeMetadata( clsClassRegistrar & );

private:

    clsUid m_ClsUid;
};


// MACRO for instantiation

#define NEXPRIMEXCEPTION_DECL(TYPE,NAME,INST)          \
    typedef nexPrimException<TYPE,INST> NAME;          \
    template <class T> class clsTypeAdapter;           \
    typedef clsTypeAdapter<NAME> NAME ## Adapter

//
// Use this macro in the .C file.
//
// Remember to include cow_List.T!
// Remember to include clsTypeAdapter.T!
//
#define NEXPRIMEXCEPTION_IMPL(TYPE,NAME,INST)                          \
    template <> typTypeTag NAME::TypeId(void) { return TYP_TIX_ ## NAME; } \
    template class nexPrimException<TYPE,INST>;          \
    typedef clsTypeAdapter<NAME> NAME ## Adapter;                      \
    template class clsAbsTypeAdapter<NAME>;                            \
    template class clsTypeAdapter<NAME>


#define NEXPRIMEXCEPTION_SMALL_IMPL(TYPE,NAME,INST)                    \
    template <> typTypeTag NAME::TypeId(void) { return TYP_TIX_ ## NAME; } \
    template class nexPrimException<TYPE,INST>;          \
    typedef clsTypeAdapter<NAME> NAME ## Adapter;                      \
    template class clsAbsTypeAdapter<NAME>;                            \
    template class clsTypeAdapter<NAME>

#endif  // #ifdef nexPrimException_h 
