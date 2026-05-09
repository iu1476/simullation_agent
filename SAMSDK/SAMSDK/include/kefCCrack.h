/*   -*- mode: c++ -*-   */
#ifndef kefCCrack_h
#define kefCCrack_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kefCCrack.h
//
// Description:  Crack base class definition.
//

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
class ftrFeatureList;

// Class definition

class kefCCrack
{
public:

    kefCCrack();

    virtual kefCCrack* Copy() const = 0;
    virtual void Regenerate(const ftrFeatureList* fl) = 0;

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
    static const char* crackCmd();
    static const char* crackRepositoryCmd();
    static const char* setParametersCmd();
    static const char* suppressedCmd();
    static const char* suppressCmd();
    static const char* resumeCmd();

    // Members

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();

    // DDB persistence
    kefCCrack(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    static void CowDtor(clsIntCOW* cow);

private:
    clsUid m_ClsUid;
};

// Cow

COWARRAYCOW2_DECL(kefCCrack, cowVirtual);

// Map to symbolic constant
#endif /* kefCCrack_h */
