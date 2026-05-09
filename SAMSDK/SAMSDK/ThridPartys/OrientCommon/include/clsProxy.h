// -*- Mode: C++ -*-
#ifndef clsProxy_h
#define clsProxy_h
// Begin local includes
#include <cowCountedHld.h>

class clsAgentProxy;
class clsWriteVisitor;
class clsFieldHandle;

////////////////////////////////////////////////////////////////////////////
// Implementation of the wrapper around a COW that only loads the object
// when it is referenced.

template <class COW> class clsProxy
{
public:
    // Creates a proxy to an empty object (NULL).
    clsProxy()
        : m_cow( NULL ),
          m_agent( NULL ) {}

    // Creates a proxy to a newly created object.
    clsProxy( const COW &value )
        : m_cow( value ),
          m_agent( NULL ) {}

    // Creates a proxy to an object in the database.
    clsProxy( clsAgentProxy &agent )
        : m_cow( NULL ),
          m_agent( &agent ) {}

    // Retrieves the object's const COW from the database.
    const COW &ConstGet() const;

    // Retrieves the object's COW from the database.
    COW &Get();

    // Returns true if the referred object is non-NULL.
    bool HasValue() const;

    // Returns true if the referred object has been loaded from the database.
    bool IsLoaded() const;

    // Writes the referred object to the visitor.
    void DBWrite(const clsWriteVisitor& parentWv, const clsFieldHandle& fieldHandle) const;

private:
    cowCountedHld<clsAgentProxy> m_agent; // 0, 0; 8, 1
    COW m_cow; // 16, 2
};

#define CLSPROXY_DECL(COW,NAME)              typedef clsProxy<COW> NAME
#define CLSPROXY_IMPL(COW,NAME)              template class clsProxy<COW>

#define CLS_READ_PROXY(VISITOR,TYPE,MEMBER)   *(VISITOR).MakeAgentProxy(#MEMBER, TYPE::TypeId())
#define CLS_READ_PROXY_I(VISITOR,TYPE,MEMBER) *(VISITOR).MakeAgentProxy(clsFieldHandle(#MEMBER,e_ ## MEMBER), TYPE::TypeId())

#define CLS_WRITE_PROXY(VISITOR,MEMBER)       MEMBER.DBWrite(VISITOR,#MEMBER)
#define CLS_WRITE_PROXY_I(VISITOR,MEMBER)     MEMBER.DBWrite(VISITOR,clsFieldHandle(#MEMBER,e_ ## MEMBER))

#define CLS_ATTR_PROXY(MEMBER,CLASS)          CLS_ATTR_OBJ(MEMBER,CLASS)
#define CLS_ATTR_PROXY_I(MEMBER,CLASS)        CLS_ATTR_OBJ_I(MEMBER,CLASS)

#endif
