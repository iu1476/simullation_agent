#ifndef kprCDirectDampingByFrequency_h
#define kprCDirectDampingByFrequency_h

// Begin local includes
#include <kprCDirectDampByFreqComp.h>
#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class kprCDirectDampingByFrequency
{
public:

    kprCDirectDampingByFrequency();
    kprCDirectDampingByFrequency* Copy() const;

    void AssertValid() const;

    // Data members

    kprCDirectDampingByFrequencyComponentList components;

    clsUid m_ClsUid;

    // Static data members

    static const char* componentsCmd();
    static const char* directDampingByFrequencyCmd();

    // Database interface
    kprCDirectDampingByFrequency(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void  Dtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

};

COWCOW_DECL(kprCDirectDampingByFrequency)

#endif