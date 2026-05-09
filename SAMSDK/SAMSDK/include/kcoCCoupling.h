/*   -*- mode: c++ -*-   */
#ifndef kcoCCoupling_h
#define kcoCCoupling_h


// Includes

// Forward declarations
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

// Begin local includes
#include <BasicConstants.h>
#include <kcoCConstraint.h>
#include <rgnCRegion.h>
#include <rgnCRegionList.h>
#include <kcoCSymConst.h>
#include <clsUid.h>
#include <dtmCDatumRef.h>

// Class definition

class kcoCCoupling: public kcoCConstraint
{
  public:

    kcoCCoupling();
    virtual kcoCConstraint* Copy() const;

    // Services

    virtual void AssertValid() const;     // Consistency check
    virtual rgnCRegionList Regions(rgnCRegionType) const;
    virtual rgnCRegionList ConstGetContactNodeSets() const;

    // Data members

    rgnCRegion surface; // 24
    rgnCRegion refPoint; //144
    double influenceRadius; // 264,33
    kcoCCouplingTypeEnm couplingType; // 272, 68
    dtmCDatumRef csys; // 280
    bool u1; // 352
    bool u2;
    bool u3;
    bool ur1;
    bool ur2;
    bool ur3;
    kcoCWeightingMethodEnm weightingMethod; // 360, 90
    rgnCRegion couplingNodes; // 368

    static inline double influenceRadiusDef();
    static inline kcoCCouplingTypeEnm couplingTypeDef();
    static inline bool u1Def();
    static inline bool u2Def();
    static inline bool u3Def();
    static inline bool ur1Def();
    static inline bool ur2Def();
    static inline bool ur3Def();
    static inline kcoCWeightingMethodEnm weightingMethodDef();

    static const char* constructorCmd();
    static const char* setParametersCmd();
    static const char* surfaceCmd();
    static const char* refPointCmd();
    static const char* influenceRadiusCmd();
    static const char* couplingTypeCmd();
    static const char* csysCmd();
    static const char* u1Cmd();
    static const char* u2Cmd();
    static const char* u3Cmd();
    static const char* ur1Cmd();
    static const char* ur2Cmd();
    static const char* ur3Cmd();
    static const char* weightingMethodCmd();
    static const char* couplingNodesCmd();
    
    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // DDB persistence
    kcoCCoupling( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    
private:
    clsUid m_ClsUid;
};



inline double kcoCCoupling::influenceRadiusDef()
{
    return DBL_MAX;
}

inline kcoCCouplingTypeEnm kcoCCoupling::couplingTypeDef()
{
    return kcoC_KINEMATIC;
}

inline bool kcoCCoupling::u1Def()
{
    return true;
}

inline bool kcoCCoupling::u2Def()
{
    return true;
}

inline bool kcoCCoupling::u3Def()
{
    return true;
}

inline bool kcoCCoupling::ur1Def()
{
    return true;
}

inline bool kcoCCoupling::ur2Def()
{
    return true;
}

inline bool kcoCCoupling::ur3Def()
{
    return true;
}

inline kcoCWeightingMethodEnm kcoCCoupling::weightingMethodDef()
{
    return kcoC_UNIFORM;
}

#endif /* kcoCCoupling_h */
