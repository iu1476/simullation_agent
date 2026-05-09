#ifndef kprCStructuralDamping_h
#define kprCStructuralDamping_h

// Begin local includes
#include <kprCStructuralDampingComponent.h>
#include <cowCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class kprCStructuralDamping
{
public:

    kprCStructuralDamping();
    kprCStructuralDamping* Copy() const;

    void AssertValid() const;

    // Data members

    kprCStructuralDampingComponentList components;

    clsUid m_ClsUid;

    // Static data members

    static const char* componentsCmd();
    static const char* structuralDampingCmd();

    // Database interface
    kprCStructuralDamping(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void  Dtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
};

COWCOW_DECL(kprCStructuralDamping)

#endif 