/* -*- mode: c++ -*- */
#ifndef pslHitUtils_h
#define pslHitUtils_h

// Includes

// Begin local includes
#include <cowListInt.h>
#include <cowListUint.h>
#include <QString>
#include <gslBBox.h>
#include <omuVarrayPtr.h>

class omiBlkBitVect;
class gdyCompositeHitSet;
class ftrFeatureList;
class ftrPrimaryObject;
class gslDot;
class gslPoint;
class gdyScene;
CLSxo1DARRAYLIST_DECL(gslPoint, gslArrayPoint);


// Returns all faces,edges,verts of cells, edges,verts of faces, verts of edges
void pslGetLowerDimEntities(
	const ftrFeatureList& flist,
	const gdyCompositeHitSet& hitset,
	gdyCompositeHitSet& lowerDimHitset,
	bool include_ref_body = true
);

// Removes all faces,edges,verts of cells, edges,verts of faces, verts of edges
void pslRemoveLowerDimEntities(
	const ftrFeatureList& flist,
	gdyCompositeHitSet& hitset,
	bool includeRefBody = true
);

void pslGetVertices(
	const ftrFeatureList& flist,
	const gdyCompositeHitSet& iHitSet,
	gdyCompositeHitSet& oVertexHitSet,
	bool iIncludeNodes = false,
	bool iIncludeRefPts = false
);

// in case of reference points, if associated node not found, it is
// added as a reference point hit
void pslGetAssociatedNodesFromVertices(
	const ftrPrimaryObject* ipPrimObj,
	const gdyCompositeHitSet& iHitSet,
	gdyCompositeHitSet& oNodeHitSet
);


///quick utility to generate a gdyCompositeHitSet from all the nodes associated
/// to the mesh entities in the region
void pslHitSetToNodes(
	const gdyCompositeHitSet* regionset,
	gdyCompositeHitSet* nodeset,
	const ftrFeatureList& feat_list
);

gslBBox pslGetBBox(
	const gdyCompositeHitSet& hitset,
	const ftrFeatureList& feat_list
);

// caller has to delete the memory associated iwth oldStyleHits
// using pslDeleteHitRecords(oldStyleHits)
void pslConvertHitsetToVarray(
	const gdyCompositeHitSet& hitset,
	omuVarrayPtr& oldStyleHits
);

QString pslGetPointNameFromHits(
	const ftrFeatureList& flist,
	const gdyCompositeHitSet* hits, 
	const ftrPrimaryObject& po
);

QString pslGetFullPointName(
	const ftrFeatureList& flist, 
	gslDot& dot,
	const ftrPrimaryObject& po
);


// returns whether a solid, shell, wire and/or ambiguous bodies
// are connected to the given hit set. (an edge shared between solids and
// shells is considered ambiguous.)
void pslUnderlyingRegionTypesFromHits(
	const gdyScene*,
	const gdyCompositeHitSet* compHits,
	bool& hasSolids, 
	bool& hasShells, 
	bool& hasWires, 
	bool& hasRefPts,
	bool& hasAmbiguous
);

void pslPointArrayFromEdgeHits(
	const gdyCompositeHitSet& hits,
	const ftrFeatureList& flist,
	gslArrayPoint& points1,
	gslArrayPoint& points2
);

void pslPointArrayFromWireHits(
	const gdyCompositeHitSet& hits,
	const ftrFeatureList& flist,
	gslArrayPoint& points1,
	gslArrayPoint& points2,
	cowListUint& entityIds
);

#endif  // #ifdef gdyutils_h
