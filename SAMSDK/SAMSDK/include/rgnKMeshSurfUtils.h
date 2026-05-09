/* -*- mode: c++ -*- */
#ifndef rgnK_MeshSurfUtils_h
#define rgnK_MeshSurfUtils_h

// Begin Local Includes

#include <cowListInt.h>
#include <omuVarrayInt.h>
#include <bmeTypes.h>
#include <rgnCSpaceDimBits.h>
#include <gdyCompositeHit.h>
#include <rgnKTypes.h>

//// End local includes

//
// Forward Declarations
//
class bmgHitRecord;
class bmeMesh;
class pslPickStep;
class ftrFeatureList;
class gdyEditor;
class gdyCompositeHitSet;
class gmeRegenerationData;

// Class definition
//

class rgnKMeshSurfUtils
{
public:

	// Compute sidedness need and fill up the arrays
	static bool ComputeMeshSidednessNeed(
		const pslPickStep* _pickMeshSurfStep,
		const ftrFeatureList* evalRep,
		gdyCompositeHitSet& flipset,
		gdyCompositeHitSet& sideset,
		gdyCompositeHitSet& endset,
		bool _editing = false,
		bool interiorOn = false
	);

	// Flip geom selections
	static void FlipMeshSelections(
		const pslPickStep* flipStep,
		gdyEditor* editor,
		gdyCompositeHitSet& entset,
		gdyCompositeHitSet& flipset,
		bool side_selections,
		bool interiorOn = false
	);

	// Draw geom arrow
	static void DrawMeshArrow(
		const gdyCompositeHitSet& sideset,
		gdyCompositeHitSet& flipset,
		const ftrFeatureList* eRep,
		gdyEditor* editor,
		rgnCSpaceBits space
	);

	// Draw arrow on a single hit
	static void DrawArrowOnMeshHit(
		const bmgHitRecord* hit,
		bool flipArrows,
		const ftrFeatureList* eRep,
		gdyEditor* editor,
		rgnCSpaceBits space,
		bool refresh = true
	);

	static void ClearFaceColoring();

	// Draw edge end on all hits of the pick-step
	static void DrawMeshEdgeEnds(
		const gdyCompositeHitSet& endset,
		gdyCompositeHitSet& flipset,
		const ftrFeatureList* eRep,
		gdyEditor* editor,
		bool draw = true
	);

	// Set surface side
	static void SetSurfaceSides(
		pslPickStep* _pickMeshSurfStep,
		const gdyCompositeHitSet& sideset,
		gdyCompositeHitSet& flipset,
		rgnKSurfaceSideColorCode color,
		bool interiorOn = false
	);

	// Set Surface Ends
	static void SetSurfaceEnds(
		pslPickStep* _pickMeshSurfStep,
		const gdyCompositeHitSet& endset,
		gdyCompositeHitSet& flipset,
		rgnKSurfaceEndColorCode endId
	);

	// Update mesh surfaces to maintain user intent after mesh editing.
	static void UpdateMeshSurfaces(
		const ftrFeatureList* flist, int instId,
		const gmeRegenerationData* rData,
		bool flip_normal_op
	);

	// Get Mesh
	static const bmeMesh* GetMesh(
		const ftrFeatureList* erep,
		uint instanceId
	);

};


#endif  // #ifdef rgnKMeshSurfUtils_h