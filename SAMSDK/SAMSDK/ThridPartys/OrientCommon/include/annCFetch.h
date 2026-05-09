/* -*- mode: c++ -*- */
#ifndef annCFetch_h
#define annCFetch_h

// Begin local includes
#include <cowCountedHld.h>

// Forward declarations

// Class definition

/////////////////////////////////////////////////////////////////////////////
// This class is used to support transactions in database operations.
class annCFetchImpl
{
public:
    virtual ~annCFetchImpl() {}
    virtual void Replace() {}
};

COWCOUNTEDHLD_DECL(annCFetchImpl, annCFetchImplHld);


////////////////////////////////////////////////////////////////////////////
// This class is a reference-counted shared pointer to FetchImpl
class annCFetch
{
public:
    annCFetch(annCFetchImpl* impl) : m_hld(impl) {}
    void Replace() { m_hld.GetPtr()->Replace(); }
private:
    annCFetchImplHld m_hld;
};

#endif