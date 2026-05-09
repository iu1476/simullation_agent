/* -*- mode: c++ -*- */
#ifndef pslDisplayUtils_h
#define pslDisplayUtils_h

class ftrFeatureList;
class gslPoint;
class gslVector;
class gdyDisplayRep;
class dgbKDisplayGroupInstance;
class gdySingleCompHit;
class gdyCompositeHitSet;
class sesCPickGC;

// Begin local includes

#include <omuVarrayPtr.h>
#include <g3dPoint.h>
#include <g3dVector.h>
#include <gdyCompositeHit.h>
#include <omiBlkBitVect.h>
#include <cowListInt.h>

enum pslVector
{
    psl_NORMAL,
    psl_TANGENT,
    psl_NOVECTOR
};

void
pslGetDisplayPointsAndVectors(
    const omuVarrayPtr& hits,
    const ftrFeatureList& flist,
    const gdyDisplayRep& dispRep, // display representation
    double        spacing,  // spacing between display points
    int           minDensity,   // minimum density of display points
    g3dListPoint& points,  // display points
    g3dListVector& normals, // normals at display points
    pslVector what
);

// works only for vert,edge,face,cell,refPt,datum,node
const omiBlkBitVect*
pslGetDisplayEntities(const dgbKDisplayGroupInstance* dispInst,
    int instId,
    gdyCompHitType hitType);


void
pslExpandSetPick(const gdyCompositeHitSet* single_pick,
    gdyCompositeHitSet& expanded_picks);

void
pslExpandCurvaturePick(const gdyCompositeHitSet* single_pick,
    gdyCompositeHitSet& expanded_picks,
    bool external = true,
    bool internal = true);

void pslExpandFeaturePick(
    double angle,
    const gdySingleCompHit& single_pick,
    gdyCompHitType hittype,
    bool useFeatureEdge,
    bool limitingEanbled,
    gdyCompositeHitSet& expanded_picks,
    const sesCPickGC& pickgc
);

void pslInputPickToFeatureFaces(
    double angle,
    bool internal_flag,
    bool external_flag,
    bool skinsOnly,
    bool useFeatureEdge,
    const gdyCompositeHit& comphit,
    gdyCompositeHitSet& all_picks,
    gdyCompositeHitSet& expanded_pick
);


void pslFilterBoundingEntities(
    const gdyCompositeHitSet& in_list,
    const gdyCompositeHitSet& selected_list,
    gdyCompositeHitSet& out_list
);

////
// pslExpandAlongFeatureEdges (currently only supports nodes and elements)
////
// angle    - feature angle
// type     - gdyElementHitEnm or gdyNodeHitEnm
// firstHit - a single hit along a feature edge 
//              can be empty. if passed in should match the type passed in above
// endHit   - a single hit along the same feature edge 
//              can be empty. if passed in should match type passed in above
// retSet   - returned list of candidates of passed in type
// orderedIndices - valid only if both first and endHit are passed in.
void pslExpandAlongFeatureEdges(
    double angle,
    gdyCompHitType type,
    const gdyCompositeHit* firstHit,
    const gdyCompositeHit* endHit,
    gdyCompositeHitSet& retSet,
    cowListInt* orderedIndices = NULL
);


#endif  // #ifdef pslDisplayUtils_h