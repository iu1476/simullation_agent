#ifndef kprCStructDampingByFrequency_h
#define kprCStructDampingByFrequency_h

// Begin local includes
#include <kprCStructDampByFreqComp.h>
#include <cowCOW.h>
#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
class bioIfilter;
class bioOfilter;
class pntPrettyPrint;

class kprCStructuralDampingByFrequency
{
  public:

    kprCStructuralDampingByFrequency();
    kprCStructuralDampingByFrequency* Copy() const;

    void AssertValid() const;

    // Data members

    kprCStructuralDampingByFrequencyComponentList components;

    clsUid m_ClsUid;

    // Static data members

    static const char* componentsCmd();
    static const char* structuralDampingByFrequencyCmd();

    // Database interface
    kprCStructuralDampingByFrequency(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void  Dtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
};

COWCOW_DECL(kprCStructuralDampingByFrequency)


#endif
