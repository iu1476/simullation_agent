#ifndef kprCDirectDamping_h
#define kprCDirectDamping_h

// Begin local includes
#include <kprCDirectDampingComponent.h>
#include <cowCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class kprCDirectDamping
{
public:

    kprCDirectDamping();
    kprCDirectDamping* Copy() const;

    void AssertValid() const;

    // Data members

    kprCDirectDampingComponentList components;

    clsUid m_ClsUid;

    // Static data members

    static const char* componentsCmd();
    static const char* directDampingCmd();

    // Database interface
    kprCDirectDamping(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void  Dtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

};

COWCOW_DECL(kprCDirectDamping)

#endif