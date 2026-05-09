/*   -*- mode: c++ -*-   */
#ifndef kefCNonstructuralMass_h
#define kefCNonstructuralMass_h


// Includes

// Forward declarations
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

// Begin local includes

#include <kefCInertia.h>
#include <rgnCRegion.h>
#include <rgnCRegionList.h>
#include <clsUid.h>
#include <dtmCDatumRef.h>
#include <kefCSymConst.h>

// Class definition

class kefCNonstructuralMass : public kefCInertia
{
public:

    kefCNonstructuralMass();
    virtual kefCInertia* Copy() const;

    // Services

    virtual void AssertValid() const;     // Consistency check
    virtual rgnCRegionList Regions(rgnCRegionType) const;
    virtual void SetRegions(const rgnCRegionList& regions);

    virtual void Suppress();
    virtual void Resume();
    virtual bool IsSuppressed() const;

    // Data members

    bool suppress;
    rgnCRegion region;
    kefCUnitsEnum units;
    double magnitude;
    kefCDistributionEnum distribution;

    static inline double magnitudeDef();
    static inline kefCDistributionEnum distributionDef();

    static const char* constructorCmd();
    static const char* setParametersCmd();
    static const char* regionCmd();
    static const char* unitsCmd();
    static const char* magnitudeCmd();
    static const char* distributionCmd();

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();

    // DDB persistence
    kefCNonstructuralMass(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};


inline double kefCNonstructuralMass::magnitudeDef()
{
    return 0.0;
}
inline kefCDistributionEnum kefCNonstructuralMass::distributionDef()
{
    return kefC_MASS_PROPORTIONAL;
}

#endif  // kefCNonstructuralMass_h