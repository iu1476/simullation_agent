#ifndef kprCRayleighDampingByFreqComp_h
#define kprCRayleighDampingByFreqComp_h

// Begin local includes
#include <clsUid.h>
#include <clsxo1DArrayList.h>
#include <clsIntCOW.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class kprCRayleighDampingByFrequencyComponent
{
  public:

    kprCRayleighDampingByFrequencyComponent();
    kprCRayleighDampingByFrequencyComponent* Copy() const;

    void AssertValid() const;

    // Data members

    double frequency;
    double alpha;
    double beta;

    clsUid mClsUid;

    // Static data members

    static const char* frequencyCmd();
    static const char* alphaCmd();
    static const char* betaCmd();

    // Database interface
    kprCRayleighDampingByFrequencyComponent(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
};

CLSxo1DARRAYLIST_DECL(kprCRayleighDampingByFrequencyComponent, kprCRayleighDampingByFrequencyComponentList)

COWCOW2_DECL(kprCRayleighDampingByFrequencyComponent,cowVirtual);

#endif
