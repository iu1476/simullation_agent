#ifndef kprCCompositeDamping_h
#define kprCCompositeDamping_h

// Begin local includes
#include <clsUid.h>
#include <kprCCompositeDampingComponent.h>
#include <clsIntCOW.h>
#include <cowCOW.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

class kprCCompositeDamping
{
public:

    kprCCompositeDamping();
    kprCCompositeDamping* Copy() const;

    void AssertValid() const;

    // Data members

    kprCCompositeDampingComponentList components;

    clsUid m_ClsUid;

    // Static data members

    static const char* componentsCmd();
    static const char* compositeDampingCmd();

    // Database interface
    kprCCompositeDamping(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void  Dtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
};

COWCOW_DECL(kprCCompositeDamping)

#endif
