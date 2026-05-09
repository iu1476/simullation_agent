/*   -*- mode: c++ -*-   */
#ifndef kefCInertia_h
#define kefCInertia_h
// Includes

// Begin local includes
#include <cowArrayCOW.h>
#include <omuPrimEnum.h> 

#include <kefCFacilityTag.h>
#include <typTypeTag.h>
#include <rgnCRegionList.h>
#include <clsUid.h>
#include <clsIntCOW.h>

// Forward declarations

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition

class kefCInertia
{
public:


    kefCInertia();

    virtual kefCInertia* Copy() const = 0;

    // Enums

    // Methods
    virtual void Suppress() = 0;
    virtual void Resume() = 0;
    virtual bool IsSuppressed() const = 0;

    // Services

    virtual void AssertValid() const = 0;      // Consistency checking
    virtual rgnCRegionList Regions(rgnCRegionType) const = 0;
    virtual void SetRegions(const rgnCRegionList& regions) = 0;

    // Static data members

    static const char* nameCmd();
    static const char* copyCmd();
    static const char* inertiaCmd();
    static const char* inertiaRepositoryCmd();
    static const char* setParametersCmd();
    static const char* suppressedCmd();
    static const char* suppressCmd();
    static const char* resumeCmd();

    // Members

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();

    // DDB persistence
    kefCInertia(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    static void CowDtor(clsIntCOW* cow);

private:
    clsUid m_ClsUid;
};

// Cow

COWARRAYCOW2_DECL(kefCInertia, cowVirtual);

// Map to symbolic constant

// Do not instantiate for abstract class 'kefCInertia'

#endif /* kefCInertia_h */