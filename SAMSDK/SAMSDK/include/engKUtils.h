#ifndef engKUtils_h
#define engKUtils_h
// Begin local includes
#include <dtmCDatumRef.h>
#include <cowMapString2Double.h>
#include <cowMapString2ListInt.h>
#include <cowMapString2ListDouble.h>
#include <gdyCompositeHitSetMap.h>
#include <gslUtils.h>

// Forward declarations
class kefCInertia;

COWMAP_ITER_DECL(QString, dtmCDatumRef, cowMapString2DatumRef);

class ftrPrimaryObject;

void engKGetMassData(
    const ftrPrimaryObject* po,
    const gdyCompositeHitSet& hitSet,
    gdyCompositeHitSetMap& pointMassSubHitsets,
    cowMapString2Double& pointMassValues,
    cowMapString2ListDouble& pointMassInertias,
    cowMapString2DatumRef& pointMassCsysDatums,
    gdyCompositeHitSetMap& nsmSubHitsets,
    cowMapString2Double& nsmValues,
    bool iUseMesh, 
    gslFacetingAccuracy iRAValue
);

void engKGetLowerDimEntitiesForGeomPart(
    const ftrPrimaryObject* ipPrimObj,
    const gdyCompositeHitSet& iHitSet,
    gdyCompositeHitSet& oAllLowerHits
);

void engKProcessSingleInertia(
    const ftrPrimaryObject* po,
    const gdyCompositeHitSet& hitSet,

    gdyCompositeHitSetMap& pointMassSubHitsets,
    cowMapString2Double& pointMassValues,
    cowMapString2ListDouble& pointMassInertias, // i11 i22 i33 i12 i13 i23
    cowMapString2DatumRef& pointMassCsysDatums,

    gdyCompositeHitSetMap& nsmSubHitsets,
    cowMapString2Double& nsmValues,

    bool iUseMesh,
    gslFacetingAccuracy iRAValue,
    int& ioAreaMassCounter,
    int& ioVolMassCounter,
    int& ioLenMassCounter,
    int& ioTmMassCounter,
    int& ioPointMassCounter,
    bool isAllMesh,
    gdyCompositeHitSet allLowerHits,
    gdyCompositeHitSet verticiesHits,
    const kefCInertia& inertia,
    const QString& iPartNameIfApplicable,
    const QString& instanceNameIfApplicable
);

#endif