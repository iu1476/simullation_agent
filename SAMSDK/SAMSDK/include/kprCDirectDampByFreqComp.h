#ifndef kprCDirectDampByFreqComp_h
#define kprCDirectDampByFreqComp_h

// Begin local includes
#include <clsUid.h>
#include <cowCOW.h>
#include <clsxo1DArrayList.h>
#include <clsIntCOW.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class kprCDirectDampingByFrequencyComponent
{
public:

    kprCDirectDampingByFrequencyComponent();
    kprCDirectDampingByFrequencyComponent* Copy() const;

    void AssertValid() const;

    // Data members

    double frequency;
    double fraction;

    clsUid m_ClsUid;

    // Static data members

    static const char* frequencyCmd();
    static const char* fractionCriticalCmd();

    // Database interface
    kprCDirectDampingByFrequencyComponent(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

};

CLSxo1DARRAYLIST_DECL(kprCDirectDampingByFrequencyComponent, kprCDirectDampingByFrequencyComponentList);

COWCOW2_DECL(kprCDirectDampingByFrequencyComponent, cowVirtual);

#endif