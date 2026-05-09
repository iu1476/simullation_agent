#ifndef kprCRayleighDampingComponent_h
#define kprCRayleighDampingComponent_h

// Begin local includes
#include <typTypeTag.h>
#include <clsxo1DArrayList.h>
#include <cowCOW.h>
#include <clsUid.h>
#include <clsIntCOW.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class kprCRayleighDampingComponent
{
public:

    kprCRayleighDampingComponent();
    kprCRayleighDampingComponent* Copy() const;

    void AssertValid() const;

    // Data members

    int start;
    int end;
    double alpha;
    double beta;

    clsUid m_ClsUid;

    // Static data members

    static const char* startCmd();
    static const char* endCmd();
    static const char* alphaCmd();
    static const char* betaCmd();

    // Database interface
    kprCRayleighDampingComponent(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

};

CLSxo1DARRAYLIST_DECL(kprCRayleighDampingComponent, kprCRayleighDampingComponentList)

COWCOW2_DECL(kprCRayleighDampingComponent, cowVirtual);

#endif