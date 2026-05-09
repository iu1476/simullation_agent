/* -*- mode: c++ -*- */
#ifndef rgnKDisplayUtils_h
#define rgnKDisplayUtils_h

class rgnKDisplayRegion;
class ftrFeatureList;
class gslPoint;
class gslVector;
class gdyCompositeHitSet;
class dgbKDisplayGroupInstance;

// Begin local includes
#include <rgnKRegion.h>


bool
rgnKGetTangentToBeamSurface(
    const rgnKDisplayRegion& region,
    const ftrFeatureList& flist,
    gslPoint& pnt,
    gslVector& tangent
);

void
rgnKHighlightSurfaceEntities(
    const gdyCompositeHitSet& hitset,
    bool highlightLevel,
    bool tf,
    bool highlight_both_sides = false);// An override for highlighting both sides

void rgnKGetDisplayPointsAndVectors(
    const gdyCompositeHitSet& hitset,
    const ftrFeatureList& accessor_flist,
    const cowListInt& invisibleInstanceIds,
    const dgbKDisplayGroupInstance* _dgInst,
    const gdyDisplayRep& dispRep,   // display representation
    double spacing,    // spacing between display points
    int minDensity, // minimum density of display points
    g3dListPoint& points,    // display points
    g3dListVector& normals,   // tangent or normal at display points
    rgnKRegion::rgnKVector what,       // none, normal, tangent
    rgnKRegion::rgnKDisplayFilter entityTypeFilter,
    bool useUserFlipForShellNormals = false
);

void rgnKIntersectCompositeHitSet(
    gdyCompositeHitSet& lhs,
    const gdyCompositeHitSet& rhs
);

void rgnKExcludeCompositeHitSet(
	gdyCompositeHitSet& hitset,
	const gdyCompositeHitSet& excludeHits
);

void rgnKApplyPickTranslucency(bool = true);

// Convenience method for glphs of pressure penetration
bool rgnKIsPointInCurrentDisplayGroup(const rgnKRegion& pointRegion,
    const dgbKDisplayGroupInstance* dgInst);

#endif  // #ifdef rgnKDisplayUtils_h
