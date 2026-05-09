#ifndef mgtUtils_h
#define mgtUtils_h


//
// Forward declerations
//

class asoFPartInstance;
class basNewModel;
class bmgHitRecord;
class bmeFEMNodeList;
class bmeFEMElemList;
class bmeFEMEdgeList;

class ftrPrimaryObject;
class ftrFeatureList;
class gmlGeometricModel;
class gmlCoedgeList;
class gmlCoedgeGI;
class gmlFaceGI;
class gmlVertexGI;
class gmlCellGI;
class gmlScopedGCBitVect;

class mgtMeshPart;
class mgtMeshPartArray;
class mshMesh;
class bmeMesh;
class gmeMesh;
class mgtMeshMerger;
class ptoKPart;
class gdyCompositeHitSet;
class rgnCRegion;

//
// Includes
//

// Begin local includes

#include <gmlListComponent.h>
#include <gmlInstanceGC.h>
#include <gmeTypes.h>
#include <omuVarrayInt.h>
#include <gslListTransform.h>
#include <cowListInt.h>
#include <QString>
#include <rgnCRegionList.h>


extern int mgtGetPartInstanceId(const ftrPrimaryObject* the_assy, const QString& inst_name);

extern int mgtNumberOfPartsInPO(const ftrPrimaryObject*);

extern int mgtNumberOfRegionsInPO(const ftrPrimaryObject*);

extern int mgtNumberOfRegionsInGM(const gmlGeometricModel* gm);

extern int mgtNumberOfCellsInPO(const ftrPrimaryObject*);

extern const gmlCellGI* mgtGetSingleCell(const ftrPrimaryObject* po, uint& inst_id);

extern bool mgtHasCells(const ftrPrimaryObject*);

// return true if shell faces exist in geometry, or in orphan mesh (only if the default
// bool checkForShellOrphanMeshFaces = false is explicitly overridden)
extern bool mgtHasShellFaces(const ftrPrimaryObject*, bool checkForShellOrphanMeshFaces = false);

extern int mgtNumberOfShellFaces(const ftrPrimaryObject*);

extern void mgtGetShellFaces(const ftrPrimaryObject*, gmlListInstanceGC& face_list);

bool mgtHasVirtualTopology(const ftrPrimaryObject*);

extern bool mgtPartInstanceHasMesh(const asoFPartInstance* pi);

extern bool mgtPartHasMesh(const ptoKPart* the_part);

extern bool mgtRegionsHaveMesh(const ftrPrimaryObject* the_po,
	const gmlListInstanceGC& region_list,
	bool checkHigherDim = false);

extern bool mgtRegionsHavePreviewMesh(const ftrPrimaryObject* the_assy,
	const gmlListInstanceGC& region_list);

bool
mgtPOHasMesh(const ftrPrimaryObject* the_assy);

extern bool
mgtPOHasNativeMesh(const ftrPrimaryObject* the_po);

extern bool
mgtPOHasMesh(const ftrPrimaryObject* the_po,
	bool& has_native_mesh,
	bool& has_orphan_mesh);
extern bool
mgtPOHasBoundaryMesh(const ftrPrimaryObject* the_po);

extern bool
mgtElemIsPreview(const bmeMesh* mesh, uint elemId);

extern void
mgtGetNumPreviewElements(const bmeMesh* mesh,
	uint& num_tri_prev,
	uint& num_quad_prev);
extern void
mgtGetPreviewElements(bmeFEMElemList& elemList);

extern void mgtGetPreviewElementClasses(const bmeMesh* mesh, omiBlkBitVect& classIndices);

extern bool
mgtSameElement(const bmeMesh* mesh,
	const uint node_id1,
	const uint node_id2);

extern void
mgtCopyRgnsFromAssyToPart(const ftrPrimaryObject* assy,
	ptoKPart* part,
	basNewModel& model);


extern double
mgtGetShortestElemEdge(const mgtMeshPartArray& parts,
	bool bondary_edges_only);

extern double
mgtGetShortestElemEdge(const bmeMesh* mesh,
	cowListInt& node_ids);

extern double
mgtGetShortestElemEdge(const bmeMesh* mesh,
	bmeFEMEdgeList& edge_list);

extern double
mgtGetLongestElemEdge(const bmeMesh* mesh,
	bmeFEMEdgeList& edge_list);

extern bmeMesh*
mgtMergeMeshes(const asoFPartInstance** instances,
	const uint num_instances,
	const double merging_tol,
	bool remove_duplicate_elements,
	gmeMergeNodesEnm merge_nodes_type);


extern void
mgtPreviewMergeMeshes(const asoFPartInstance** instances,
	const uint num_instances,
	const double merging_tol,
	bool remove_duplicate_elements,
	bool merge_boundary_only);

extern void
mgtMergeNodes(const ftrPrimaryObject* primary_obj,
	gmeMesh* mesh,
	cowListInt& node_ids,
	const double merging_tol,
	bool remove_duplicate_elements,
	const bmeFEMNodeList& bottom_up_nodes,
	bool keepHighLabel = false);



extern void
mgtPreviewMergedNodes(const bmeMesh* mesh,
	cowListInt& node_ids,
	const double merging_tol,
	bool remove_duplicate_elements,
	bmeFEMNodeList* bottom_up_nodes,
	bool keepHighLabels);

// get the nodes that will be merged
extern omuVarrayInt** mgtGetPreviewMergedNodes(omuVarrayInt& inst_ids);

extern omuVarrayInt** mgtGetPreviewMergedNodes();;


// get the merged nodes after merging
extern omuVarrayInt* mgtGetMergedNodes();

extern void
mgtMergeNodes(const ftrPrimaryObject* primary_obj,
	gmeMesh* mesh,
	const uint node1,
	const uint node2,
	const bmeFEMNodeList& bu_nodes,
	bool remove_duplicate_elements,
	bool keepHighLabel = false);

extern bool
mgtPartiallyMeshed(const ftrPrimaryObject* po,
	gmlListInstanceGC& gcs);

extern bool
mgtPartiallyMeshed(const ftrPrimaryObject* po,
	const gdyCompositeHitSet* selection);

bool
mgtVertexPartiallyMeshed(const mshMesh* mesh,
	const gmlVertexGI* vrt,
	bool& has_mesh);

bool
mgtEdgePartiallyMeshed(const mshMesh* mesh,
	const gmlCoedgeGI* vrt,
	bool& has_mesh);

bool
mgtCoedgePartiallyMeshed(const mshMesh* mesh,
	const gmlCoedgeGI* vrt,
	bool& has_mesh);

bool
mgtFacePartiallyMeshed(const mshMesh* mesh,
	const gmlFaceGI* vrt,
	bool& has_mesh);

extern bool
mgtGCsMeshed(const ftrPrimaryObject* po,
	gmlListInstanceGC& gcs);

extern bool
mgtGCsMeshed(const ftrPrimaryObject* po,
	const gdyCompositeHitSet* selection);

extern bool
mgtGCsMeshed(const mshMesh* mesh,
	const gmlListComponent& gcs);

extern void
mgtDeleteMeshIfNeeded(const QString& model_name,
	ftrPrimaryObject& po,
	const rgnCRegion& region);

//
// Return true if some of the coedges that share the edges are meshed while
// the other don't
//
extern bool
mgtCoedgesArePartiallyMeshed(const mgtMeshPart& part,
	const gmlGeometricComponent* gc,
	bool& has_mesh);

extern bool
mgtEdgePartiallyMeshed(const mshMesh* mesh,
	const gmlCoedgeGI* ce,
	bool& has_mesh);

extern bool
mgtFacePartiallyMeshed(const mshMesh* mesh,
	const gmlFaceGI* face,
	bool& has_mesh);

extern bool
mgtCoedgePartiallyMeshed(const mshMesh* mesh,
	const gmlCoedgeGI* ce,
	bool& has_mesh);

extern bool
mgtEntirePartSelected(const ftrPrimaryObject* po,
	gmlListInstanceGC& gcs);

extern bool
mgtEntirePartSelected(const gmlGeometricComponent** gcs,
	uint num_gcs);

extern void
mgtGetInstanceIds(gmlListInstanceGC& gcs,
	omuVarrayInt& ids);

extern void
mgtGetDomainRegions(const gmlListComponent& gcs,
	gmlListComponent& domain_gcs);

extern void
mgtGetMinMax(const double x1,
	const double x2,
	double& xmin,
	double& xmax);

extern bool
mgtSegmentsIntersect(const double s1_min,
	const double s1_max,
	const double s2_min,
	const double s2_max);

extern bool
mgtSegmentsIntersect(const double s1_min,
	const double s1_max,
	const double s2_min,
	const double s2_max,
	const double tol);

extern bool
mgtPOIsFullyLoaded(const basNewModel& model,
	const ftrPrimaryObject& po);

extern double mgtGetDefaultPartSeedSize(const mgtMeshPartArray& part_array,
	double& minLength,
	bool allow_zero_def = true);

extern double mgtGetDefaultPartSeedSize(const mgtMeshPart& part);

extern double mgtGetDefaultPartSeedSize(const gmlGeometricModel* this_gm);

extern void
mgtUpdateManualDiscreteCoedgesAtVertex(gmeMesh* mesh,
	const gmlVertexGI* vrt);
extern void
mgtUpdateManualDiscreteCoedgesAtCoedge(gmeMesh* mesh,
	const gmlCoedgeGI* vrt);



QString
mgtGetReinfNameFromId(const ftrPrimaryObject* po, uint instId,
	uint reinfId, bool& isSkin);

uint
mgtGetReinfIdFromName(const ftrPrimaryObject* po, uint instId,
	QString reinfName, bool isSkin);

void
mgtGetGCs(const ftrPrimaryObject* po,
	const gdyCompositeHitSet* selection,
	gmlListInstanceGC& gcs);

const gmlCoedgeGI*
mgtGetCoedge(const ftrPrimaryObject* po,
	const gdyCompositeHitSet* edge_hits);

const gmlVertexGI*
mgtGetVertex(const ftrPrimaryObject* po,
	const gdyCompositeHitSet* vrt_hits);

void
mgtGetInstGCs(const rgnCRegionList& rgn_list,
	const ftrPrimaryObject* primary_obj,
	const QString& model_name,
	const uint inst_id,
	gmlListComponent& gcs);

//
// Topology based intersection
//
bool
mgtGCsIntersect(const gmlListComponent& gcs1,
	const gmlListComponent& gcs2);


//
// Get Data on edge length
// 
void
mgtGetEdgesLength(const mgtMeshPartArray& parts,
	int& num_edges,
	double& shortest_length,
	double& longest_length,
	double& average_length);

void
mgtGetEdgesLength(const mgtMeshPart& part,
	int& num_edges,
	double& shortest_length,
	double& longest_length,
	double& average_length);

void
mgtGetEdgesLength(const ftrPrimaryObject* po,
	const gdyCompositeHitSet* edge_hits,
	int& num_edges,
	double& shortest_length,
	double& longest_length,
	double& average_length);

void
mgtGetShortEdges(const mgtMeshPartArray& parts,
	const double short_edge_threshold,
	gmlListInstanceGC& short_edges);

void
mgtGetShortEdges(const mgtMeshPart& part,
	const double short_edge_threshold,
	gmlListInstanceGC& short_edges);

void
mgtGetShortEdges(const gmlListInstanceGC& target_faces,
	const double short_edge_threshold,
	gmlListInstanceGC& short_edges);


//
// Get Data on face area
// 
void
mgtGetFacesArea(const mgtMeshPartArray& parts,
	int& num_faces,
	double& smallest_area,
	double& largest_area,
	double& average_area);

void
mgtGetFacesArea(const mgtMeshPart& part,
	int& num_faces,
	double& smallest_area,
	double& largest_area,
	double& average_area);

void
mgtGetFacesArea(const ftrPrimaryObject* po,
	const gdyCompositeHitSet* face_hits,
	int& num_faces,
	double& smallest_area,
	double& largest_area,
	double& average_area);

void
mgtGetSmallFaces(const mgtMeshPartArray& parts,
	const double small_face_threshold,
	gmlListInstanceGC& small_faces);

void
mgtGetSmallFaces(const mgtMeshPart& part,
	const double small_face_threshold,
	gmlListInstanceGC& small_faces);


void
mgtGetSmallFaces(const gmlListInstanceGC& target_faces,
	const double small_face_threshold,
	gmlListInstanceGC& small_faces);


//////////////////////////////////////////////////
//
//  Identify faces that contain short edges
//

void
mgtGetFacesWithShortEdge(const mgtMeshPartArray& parts,
	const double short_edge_threshold,
	gmlListInstanceGC& faces_short_edge);

void
mgtGetFacesWithShortEdge(const mgtMeshPart& part,
	const double short_edge_threshold,
	gmlListInstanceGC& faces_short_edge);

void
mgtGetFacesWithShortEdge(const gmlListInstanceGC& target_faces,
	const double short_edge_threshold,
	gmlListInstanceGC& faces_short_edge);

///////////////////////////////////////////////////////////
// Return false if face is not four sided.
// Warning: only the face first in HitSet is tested
bool
mgtGetFaceAspectRatio(const ftrPrimaryObject* po,
	const gdyCompositeHitSet* face_hits,
	double& aspect_ratio);


void
mgtGetSliverFaces(const mgtMeshPartArray& parts,
	const double sliver_face_threshold,
	gmlListInstanceGC& sliver_faces);

void
mgtGetSliverFaces(const mgtMeshPart& part,
	const double sliver_face_threshold,
	gmlListInstanceGC& sliver_faces);

void
mgtGetSliverFaces(const gmlListInstanceGC& target_faces,
	const double sliver_face_threshold,
	gmlListInstanceGC& sliver_faces);

bool
mgtGetAngleAtVertex(const gmlCoedgeGI* ce1,
	const gmlCoedgeGI* ce2,
	double& angle);

void
mgtGetFacesWithSmallAngles(const mgtMeshPartArray& parts,
	const double max_corner_angle,
	gmlListInstanceGC& small_angle_faces);

void
mgtGetFacesWithSmallAngles(const mgtMeshPart& part,
	const double max_corner_angle,
	gmlListInstanceGC& small_angle_faces);

void
mgtGetFacesWithSmallAngles(const gmlListInstanceGC& target_faces,
	const double max_corner_angle,
	gmlListInstanceGC& small_angle_faces);

bool
mgtFaceHasSmallCornerAngle(const gmlFaceGI* face,
	const double max_corner_angle);

//
//  Topological queries 
//



void
mgtGetRedundantVertices(const mgtMeshPartArray& parts,
	gmlListInstanceGC& redundant_vrts);

void
mgtGetRedundantVertices(const mgtMeshPart& parts,
	gmlListInstanceGC& redundant_vrts);

void
mgtGetRedundantVertices(const gmlListInstanceGC& target_faces,
	gmlListInstanceGC& redundant_vrts);

bool
mgtRedundantVertex(const gmlVertexGI* v);


void
mgtGetIsolatedVertices(const mgtMeshPartArray& parts,
	gmlListInstanceGC& redundant_vrts);

void
mgtGetIsolatedVertices(const mgtMeshPart& parts,
	gmlListInstanceGC& redundant_vrts);

void
mgtGetIsolatedVertices(const gmlListInstanceGC& target_faces,
	gmlListInstanceGC& redundant_vrts);

bool
mgtIsolatedVertex(const gmlVertexGI* v);


void
mgtGetRedundantEdges(const mgtMeshPartArray& parts,
	gmlListInstanceGC& redundant_edges);

void
mgtGetRedundantEdges(const mgtMeshPart& parts,
	gmlListInstanceGC& redundant_edge);
void
mgtGetRedundantEdges(const gmlListInstanceGC& target_faces,
	gmlListInstanceGC& redundant_edge);

bool
mgtRedundantEdge(const gmlCoedgeGI* edge);

bool
mgtRedundantEdge(const gmlCoedgeGI* edge,
	bool include_seams);

void
mgtGetScratchEdges(const mgtMeshPartArray& parts,
	gmlListInstanceGC& scratch_edges);

void
mgtGetScratchEdges(const mgtMeshPart& parts,
	gmlListInstanceGC& scratch_edge);

void
mgtGetScratchEdges(const gmlListInstanceGC& target_faces,
	gmlListInstanceGC& scratch_edge);

bool
mgtScratchEdge(const gmlCoedgeGI* edge);


// Redundant entities is the sum of isolated vertices, redundant edges
// and vertices and scratch edges
void
mgtGetRedundantEntities(const mgtMeshPartArray& parts,
	gmlListInstanceGC& redundant_ents);

void
mgtGetRedundantEntities(const mgtMeshPart& part,
	gmlListInstanceGC& redundant_ents);

void
mgtGetRedundantEntities(const gmlListInstanceGC& target_faces,
	gmlListInstanceGC& redundant_ents);

//
// Get entities (edges and vertices) with corner angles smaller 
// than a given angle (radians)
//
void
mgtGetSmallCornerEntities(const mgtMeshPartArray& parts,
	const double max_angle_tol,
	gmlListInstanceGC& sharp_ents);

void
mgtGetSmallCornerEntities(const mgtMeshPart& part,
	const double max_angle_tol,
	gmlListInstanceGC& sharp_ents);


void
mgtGetSmallCornerEntities(const gmlListInstanceGC& target_faces,
	const double max_angle_tol,
	gmlListInstanceGC& sharp_ents);


//////////////////////////////////////////////////////
//
// Queries for blend faces
//
//  Get the blend faces that have a radius smaller than 
//  a given value

bool
mgtGetBlendRadius(const ftrPrimaryObject* po,
	const gdyCompositeHitSet* face_hits,
	double& radius);


void
mgtGetSmallRadiusBlends(const mgtMeshPartArray& parts,
	const double rad_tol,
	gmlListInstanceGC& blend_faces);

void
mgtGetSmallRadiusBlends(const mgtMeshPart& part,
	const double rad_tol,
	gmlListInstanceGC& blend_faces);


void
mgtGetSmallRadiusBlends(const gmlListInstanceGC& target_faces,
	const double rad_tol,
	gmlListInstanceGC& blend_faces);

bool
mgtGetBlendRadius(const gmlFaceGI* face,
	double& radius);


//  Get the blend faces that have a subtended angle larger than 
//  a given value
bool
mgtGetBlendSubtendAngle(const ftrPrimaryObject* po,
	const gdyCompositeHitSet* face_hits,
	double& subtend_angle);
void
mgtGetLargeSubtendAngBlends(const mgtMeshPartArray& parts,
	const double ang_tol_deg,
	gmlListInstanceGC& blend_faces);

void
mgtGetLargeSubtendAngBlends(const mgtMeshPart& part,
	const double ang_tol_deg,
	gmlListInstanceGC& blend_faces);
void
mgtGetLargeSubtendAngBlends(const gmlListInstanceGC& target_faces,
	const double ang_tol_deg,
	gmlListInstanceGC& blend_faces);

bool
mgtGetBlendSubtendAngle(const gmlFaceGI* face,
	double& subtend_angle);

bool
mgtCombinedVTFace(const ftrPrimaryObject* po,
	const gdyCompositeHitSet* face_hits);

//////////////////////////////////////////////////////
//
// Queries for stair feature
//

void
mgtGetSmallStairFaces(const mgtMeshPartArray& parts,
	const double stair_height_tol,
	const double dihedral_angle_tol,
	gmlListInstanceGC& stair_faces);

void
mgtGetSmallStairFaces(const mgtMeshPart& part,
	const double stair_height_tol,
	const double dihedral_angle_tol,
	gmlListInstanceGC& stair_faces);

void
mgtGetSmallStairFaces(const gmlListInstanceGC& target_faces,
	const double stair_height_tol,
	const double dihedral_angle_tol,
	gmlListInstanceGC& stair_faces);

bool
mgtCheckStairness(const ftrPrimaryObject* po,
	const gdyCompositeHitSet* face_hits,
	const double dihedral_angle_tol,
	double& height);

bool
mgtCheckStairness(const gmlFaceGI* face,
	const double dihedral_angle_tol,
	double& height);

extern bool
mgtProjectPointToGeom(
	const gmlGeometricModel* the_gm,
	const gmlCompType host_type,
	const gmlGeometricComponent* host_ent,
	const gslPoint& approx_point, gslPoint& proj_point,
	double& distSquared, double searchTolerance = -1.0);

extern bool
mgtElemEdgeDeviationFromGeom(ftrPrimaryObject* primary_obj,
	const bmeMesh* mesh,
	const bmgHitRecord* edge_hit,
	double& distSquared,
	double& deviation_factor);

extern bmeFEMEdgeList*
mgtGetIntersectProxMeshEdges(const bmeMesh* boundaryMesh,
	bool forRefinement = false,
	double proximityTol = 1.0e-5);


bool
mgtGetUnmeshedRegions(const ftrPrimaryObject* po,
	const QString& model_name,
	gmlScopedGCBitVect& gcs);

void mgtUpdatePartRgns(mgtMeshMerger*,
	const ftrPrimaryObject* po,
	uint,
	uint
);


#endif  // #ifdef mgtUtils_h