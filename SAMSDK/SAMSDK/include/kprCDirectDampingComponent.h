#ifndef kprCDirectDampingComponent_h
#define kprCDirectDampingComponent_h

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

class kprCDirectDampingComponent
{
public:

    kprCDirectDampingComponent();
    kprCDirectDampingComponent* Copy() const;

    void AssertValid() const;

    // Data members

    int start;
    int end;
    double fraction;

    clsUid m_ClsUid;

    // Static data members

    static const char* startCmd();
    static const char* endCmd();
    static const char* fractionCmd();

    // Database interface
    kprCDirectDampingComponent(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
};

CLSxo1DARRAYLIST_DECL(kprCDirectDampingComponent, kprCDirectDampingComponentList);

COWCOW2_DECL(kprCDirectDampingComponent, cowVirtual);

#endif