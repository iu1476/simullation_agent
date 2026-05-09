#ifndef kprCStructDampByFreqComp_h
#define kprCStructDampByFreqComp_h

// Begin local includes
#include <cowCOW.h>
#include <clsUid.h>
#include <clsxo1DArrayList.h>
#include <clsIntCOW.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class kprCStructuralDampingByFrequencyComponent
{
public:

    kprCStructuralDampingByFrequencyComponent();
    kprCStructuralDampingByFrequencyComponent* Copy() const;

    void AssertValid() const;

    // Data members

    double frequency;
    double factor;

    clsUid m_ClsUid;

    // Static data members

    static const char* frequencyCmd();
    static const char* factorCmd();

    // Database interface
    kprCStructuralDampingByFrequencyComponent(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
};

CLSxo1DARRAYLIST_DECL(kprCStructuralDampingByFrequencyComponent, kprCStructuralDampingByFrequencyComponentList);

COWCOW2_DECL(kprCStructuralDampingByFrequencyComponent, cowVirtual);

#endif