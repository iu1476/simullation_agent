/* -*- mode: c++ -*- */
#ifndef mshMeshEditUtils_h
#define mshMeshEditUtils_h

//
// Includes
//


// Begin local includes
#include <bmgHitRecord.h>
#include <gslPoint.h>
#include <gmeMesh.h>

class gmlGeometricModel;
class mshMesh;
class ftrPrimaryObject;
class gdyCompositeHit;


//
// Function prototypes
//

extern int mshCreateNode(gmeMesh* mesh, const gslPoint& xyz, int user_label);

extern void mshProjectNodesToGeom(ftrPrimaryObject* primary_obj,
    int inst_id,
    bmeMesh* mesh,
    const cowListInt& node_ids);

extern const gmlGeometricModel* mshConstGetGM(const ftrPrimaryObject* po, uint instId);


extern void mshCowIntsToCompHit(const cowListInt& cowlist, gdyCompositeHit* comphit);

extern void mshGetPositionOnMeshEdgeFromParam(const bmeMesh* mesh,
    const bmgHitRecord* edge_hit,
    double normalized_param,
    gslPoint& root_point);

// check if an element edge is hosted by a face while bounds elements hosted by different faces
extern bool mshEdgeBoundsPocketElems(ftrPrimaryObject* primary_obj,
    mshMesh* mesh,
    const bmgHitRecord* edge_hit);

extern int mshSplitEdge(ftrPrimaryObject* primary_obj,
    mshMesh* mesh,
    const bmgHitRecord* edge_hit,
    bool split_at_mid_pt,
    double split_param
);

#endif  // #ifdef mshMeshEditUtils_h