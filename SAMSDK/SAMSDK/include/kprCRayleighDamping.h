#ifndef kprCRayleighDamping_h
#define kprCRayleighDamping_h

// Begin local includes
#include <kprCRayleighDampingComponent.h>
#include <cowCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class kprCRayleighDamping
{
public:

    kprCRayleighDamping();
    kprCRayleighDamping* Copy() const;

    void AssertValid() const;

    // Data members

    kprCRayleighDampingComponentList components;

    clsUid m_ClsUid;

    // Static data members

    static const char* componentsCmd();
    static const char* rayleighDampingCmd();

    // Database interface
    kprCRayleighDamping(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void  Dtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
};

COWCOW_DECL(kprCRayleighDamping)

#endif