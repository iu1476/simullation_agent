#ifndef kprCRayleighDampingByFreq_h
#define kprCRayleighDampingByFreq_h

// Begin local includes
#include <kprCRayleighDampByFreqComp.h>
#include <cowCOW.h>
#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class kprCRayleighDampingByFrequency
{
public:

    kprCRayleighDampingByFrequency();
    kprCRayleighDampingByFrequency* Copy() const;

    void AssertValid() const;

    // Data members

    kprCRayleighDampingByFrequencyComponentList components;

    clsUid mClsUid;

    // Static data members

    static const char* componentsCmd();
    static const char* rayleighDampingByFrequencyCmd();

    // Database interface
    kprCRayleighDampingByFrequency(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void  Dtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

};

COWCOW_DECL(kprCRayleighDampingByFrequency)

#endif