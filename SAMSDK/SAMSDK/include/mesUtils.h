/* -*- mode: c++ -*- */
#ifndef mesUtils_h
#define mesUtils_h

//
// Includes
//

// Begin local includes
#include <rgnCSpaceDimBits.h>
#include <bmeTypes.h>

class ftrFeatureList;
class bmeMesh;
class bmeFEMNodeList;
class mesEvaluatedMesh;
class bmgHitRecord;
class bmeFEMListSet;
class gdyCompositeHitSet;
class gmeMesh;
class gmeMeshUndoWrapper;

const bmeMesh* mesConstGetMesh(const ftrFeatureList& flist,
    int instId);

bool mesMeshExists(const ftrFeatureList& flist,
    int instId);

void mesDeleteMesh(ftrFeatureList& flist,
    int instId);

bmeMesh* mesGetMesh(ftrFeatureList& flist,
    int instId);

void mesSetMesh(ftrFeatureList& flist,
    int instId,
    bmeMesh* mesh);

void mesSetMesh(ftrFeatureList& flist,
    int instId,
    gmeMesh* mesh,
    gmeMeshUndoWrapper& undo);

const mesEvaluatedMesh*
mesConstGetEvaluatedMesh(const ftrFeatureList& flist,
    int instId);

mesEvaluatedMesh* mesGetEvaluatedMesh(ftrFeatureList& flist,
    int instId);

void mesUpdateSpaceAndDim(const ftrFeatureList* flist,
    const bmgHitRecord* rec,
    rgnCSpaceBits& space,
    rgnCDimBits& dim);

void mesUpdateSpaceAndDim(const bmeMesh* mesh,
    bmeCType ctype,
    uint index,
    rgnCSpaceBits& space,
    rgnCDimBits& dim);

void mesUpdateSpaceAndDim(const gdyCompositeHitSet& hitset,
    const ftrFeatureList& flist,
    rgnCSpaceBits& space,
    rgnCDimBits& dim);

// Fill the given list with all corner nodes (in the mesh stored in the list)
void mesGetCornerNodeIds(bmeFEMNodeList& nodeList);

// Fill the given list with all corner nodes (in the mesh stored in the list)
// or fill with all nodes, depending on the mesh shape
void mesGetPorePressureNodeIds(bmeFEMNodeList& nodeList);

#endif
