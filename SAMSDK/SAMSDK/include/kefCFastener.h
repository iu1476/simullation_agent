/*   -*- mode: c++ -*-   */
#ifndef kefCFastener_h
#define kefCFastener_h


// Includes

// Begin local includes
#include <BasicConstants.h>

#include <cowArrayCOW.h>
#include <rgnCRegionList.h>

#include <kefCFacilityTag.h>
#include <typTypeTag.h>
#include <clsUid.h>
#include <clsIntCOW.h>
#include <dtmCDatumRef.h>
#include <kefCSymConst.h>

// Forward declarations

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition

class kefCFastener
{
public:

    kefCFastener();

    virtual kefCFastener* Copy() const = 0;

    // Enums

    // Methods
    void Suppress();
    void Resume();

    bool IsSuppressed() const { return suppress; }

    // Services
    virtual void AssertValid() const;
    virtual rgnCRegionList Regions(rgnCRegionType) const = 0;
    virtual void SetRegions(const rgnCRegionList& regions) = 0;

    // Static data members

    static const char* nameCmd();
    static const char* copyCmd();
    static const char* fastenerCmd();
    static const char* fastenerRepositoryCmd();
    static const char* setParametersCmd();
    static const char* regionCmd();
    static const char* csysCmd();
    static const char* ur1Cmd();
    static const char* ur2Cmd();
    static const char* ur3Cmd();
    static const char* couplingCmd();
    static const char* influenceRadiusCmd();
    static const char* weightingMethodCmd();

    static const char* suppressedCmd();
    static const char* suppressCmd();
    static const char* resumeCmd();

    // Members
    bool suppress;
    rgnCRegion region;
    dtmCDatumRef csys;
    bool ur1, ur2, ur3;
    double influenceRadius;
    kefCWeightingMethodEnum weightingMethod;
    kefCCouplingEnum coupling;

    // Messaging/database interface
    static inline bool ur1Def();
    static inline bool ur2Def();
    static inline bool ur3Def();
    static inline kefCCouplingEnum couplingDef();
    static inline kefCWeightingMethodEnum weightingMethodDef();
    static inline double influenceRadiusSolverValue();

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();

    // DDB persistence
    kefCFastener(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    static void CowDtor(clsIntCOW* cow);

private:
    clsUid m_ClsUid;
};

inline bool kefCFastener::ur1Def()
{
    return true;
}

inline bool kefCFastener::ur2Def()
{
    return true;
}

inline bool kefCFastener::ur3Def()
{
    return true;
}

inline double kefCFastener::influenceRadiusSolverValue()
{
    return DBL_MAX;
}

inline kefCCouplingEnum kefCFastener::couplingDef()
{
    return kefC_CONTINUUM;
}

inline kefCWeightingMethodEnum kefCFastener::weightingMethodDef()
{
    return kefC_UNIFORM_WEIGHTING_METHOD;
}

// Cow
COWARRAYCOW2_DECL(kefCFastener, cowVirtual);

// Map to symbolic constant

// Do not instantiate for abstract class 'kefCFastener'

#endif /* kefCFastener_h */