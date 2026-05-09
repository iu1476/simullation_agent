#ifndef kprCCompositeDampingComponent_h
#define kprCCompositeDampingComponent_h

// Begin local includes
#include <clsUid.h>
#include <cowCOW.h>
#include <clsxo1DArrayList.h>
#include <clsIntCOW.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

class kprCCompositeDampingComponent
{
  public:

    kprCCompositeDampingComponent();
    kprCCompositeDampingComponent* Copy() const;

    void AssertValid() const;

    // Data members

    int start;
    int end;

    clsUid m_ClsUid;

    // Static data members

    static const char* startCmd();
    static const char* endCmd();

    // Database interface
    kprCCompositeDampingComponent(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
};

CLSxo1DARRAYLIST_DECL(kprCCompositeDampingComponent, kprCCompositeDampingComponentList)

COWCOW2_DECL(kprCCompositeDampingComponent,cowVirtual);

#endif
