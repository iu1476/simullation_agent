/* -*- mode: c++ -*- */

#ifndef dgpKUtilsh
#define dgpKUtilsh


//
// Begin local includes
//
#include <expEnums.h>
#include <cowListInt.h>
#include <utlBtreeInt2BitVect.h>

//
// SECTION: Forward declarations
//
class dgpKLeafState;
class gmlGeometricModel;
class cowString;
class rgnKRegion;
class bmeMesh;
class omuPrimitive;
class dgpKScene;
class sesCDisplayOptions;
class smgCut;

//
// SECTION: Class definition
//

class dgpKUtils
{
public:

	static void SetLeafState(
		dgpKLeafState* leafState,
		const gmlGeometricModel* gm,
		expActionEnm action,
		const omiBlkBitVect& cellVec,
		const omiBlkBitVect& faceVec,
		const omiBlkBitVect& edgeVec,
		const omiBlkBitVect& vertVec);

	static void ProcessRegionCells(
		const rgnKRegion& region,
		uint instId,
		omiBlkBitVect& cellVec);

	static void ProcessRegionFaces(
		const rgnKRegion& region,
		uint instId,
		omiBlkBitVect& faceVec);

	static void ProcessRegionEdges(
		const rgnKRegion& region,
		uint instId,
		omiBlkBitVect& edgeVec);

	static void ProcessRegionElements(
		const rgnKRegion& region,
		const bmeMesh* mesh,
		dgpKLeafState* leafState);

	static void ProcessRegionNodes(
		const rgnKRegion& region,
		const bmeMesh* mesh,
		dgpKLeafState* leafState);

	static void ProcessRegionRefPts(
		const rgnKRegion& region,
		dgpKLeafState* leafState);

	static omuPrimitive* LeafSequence(
		const utlBtreeInt2BitVect& map);

	static void ProcessCutPosition(
		dgpKScene*,
		sesCDisplayOptions&,
		bool forceRecompute = false);

	static void GetCutRange(
		dgpKScene*,
		smgCut*,
		float& min,
		float& max);

private:
};

#endif // #ifndef dgpKUtilsh 
