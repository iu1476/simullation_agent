/* -*- mode: c++ -*- */

#ifndef SAMMeshEditEnum_h
#define SAMMeshEditEnum_h

//
// Begin Local Includes
//
#include <omuPrimEnum.h>

//
// Forward Declarations
//

//
// Constants
//

//
// Class definition
//

enum ExtrudeTypeEnum 
{
	PointToLine = 0,
	LineToShell,
	ShellToSolid
};
typedef omuPrimEnum<ExtrudeTypeEnum, 1> ExtrudeTypeConst;

enum BreakBeamTypeEnum
{
	Quantity,
	Length,  
	Distance, 
	Ratio,	
	SplitNode,
	Projection,
	SplitLine,
	SplitPlane
	
};
typedef omuPrimEnum<BreakBeamTypeEnum, 1> BreakBeamTypeConst;

enum NodeFromTypeEnum
{
	FormStart,
	FormEnd
};
typedef omuPrimEnum<NodeFromTypeEnum, 1> NodeFromTypeConst;

enum BeamToShellTypeEnum 
{
	Auto = 0, 
	Manual   
};
typedef omuPrimEnum<BeamToShellTypeEnum, 1> BeamToShellTypeConst;

enum BeamTypeEnum
{
	Profile_T = 0,
	Profile_L,
	Profile_Rectangular
};
typedef omuPrimEnum<BeamTypeEnum, 1> BeamTypeConst;

enum OpeningMeshTypeEnum 
{
	CircleHole,
	Manhole,
	RectangleHole,
	RoundedRectangleHole
};
typedef omuPrimEnum<OpeningMeshTypeEnum, 1> OpeningMeshTypeConst;

enum CornerBracketTypeEnum
{
	Positive,
	Negative,
	TwoArcs,
	Parabola
};
typedef omuPrimEnum<CornerBracketTypeEnum, 1> CornerBracketTypeConst;

enum BreakShellTypeEnum
{
	TwoQuad = 0,
	ThreeQuad,
	FourQuad,
	FourQuadAtEdge
};
typedef omuPrimEnum<BreakShellTypeEnum, 1> BreakShellTypeConst;

enum OrientDir
{
	Pos = 0,
	Neg,
};

typedef omuPrimEnum<OrientDir, 1> OrientDirConst;

enum RefineObjectType
{
	NodeRefine = 0,
	ElementRefine,
};

typedef omuPrimEnum<RefineObjectType, 1> RefineObjectTypeConst;

enum RefinementSizeControl
{
	Division = 0,
	Dimension,
};

typedef omuPrimEnum<RefinementSizeControl, 1> RefinementSizeControlConst;


#endif  // #ifdef SAMMeshEditEnum_h
