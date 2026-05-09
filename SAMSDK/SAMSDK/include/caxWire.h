/* -*- mode: c++ -*- */
#ifndef caxWire_h
#define caxWire_h

// Begin local includes
#include <caxStruct.h>
// End local includes

/// Creates a face from wires	
int caxWire_CoverWires(
	caxENTITY* pEnt ///< cax entity
);

/// Creates a set fo faces from possibly nested wire loops
int caxWire_CoverNestedWires(
	caxENTITY_LIST* wire_bodies,
	caxBODY* final_bdy
);

/// checks if wire is open
int caxWire_IsOpen(
	caxENTITY* pEnt, ///< cax entity
	int* pStatus
);

/// checks if wire self intersects
int caxWire_SelfIntersects(
	caxBODY* pEnt, ///< cax body
	int* pStatus
);

/// makes an arc edge centered at origin 
int caxWire_MakeArcAtOrigin(
	double radius, ///< radius of an arc
	caxVector* pFromVector,
	caxVector* pNormVector,
	double arcDegree, ///< arc length in degree
	caxBODY* pWireBdy ///< Body containing a single wire
);


///Creates single arc edge, starting at given point and with given center.
int caxWire_MakeArcCenteredAtPoint(
	caxPoint* pArcStPnt,///< start point
	caxPoint* pArcCntPnt, ///< center point
	caxVector* pNormVector, ///< normal vector
	double arcDegree, ///< arc length in degree
	caxBODY* pWireBdy ///< Body containing a single wire
);

///Create a cubic spline thru a set of points
int caxWire_MakeCubicSplineFromPoints(
	int numPoint, ///<number of points
	caxPoint** pSplPts,///Array of points to make spline
	caxVector* pStartVec, /// start direction vector
	caxVector* pEndVec, /// end direction vector
	double fitTol, /// fitting tolerance
	caxBODY* pWireBdy ///cax body containing the created spline
);
/// make ellipse
int caxWire_MakeEllipse(
	caxPoint* center, ///<cax center point
	caxVector* normal, ///< cax normal
	caxVector* mjaxis, ///< cax major axis
	int invert, ///< invert flag
	double ratio,///< ratio
	double startAngle,///< start angle
	double endAngle,///< end angle
	caxEDGE* pEdge ///< edge created
);

///Constructs a wire frame which is geometrically coincident with the given coedge. 
int caxWire_MakeFromCoedge(
	caxCOEDGE* pCoedge, /// coedge
	caxBODY* pWireBdy ///cax body containing the created copy
);

///  make from edges and points
int caxWire_MakeFromEdgesAndPoints(
	caxBODY* pBdy,///< body to modify, NULL for new body
	int ProfileIsClosed,///< flag for closed or open wire
	int nmrGeoms, ///< number of geoms
	int numpoints,///< number of points
	caxPoint* pArray,///< cax array
	int invertprofile,///flag for reverting the geom sequence
	int checkSelfInt,///< flag for checking self intersection
	caxEDGE* pEdges,///cax edges
	caxBODY* pWireBodyVpp///< cax wire body
);


///Creates a WF consisting of a single helix edge, starting at specified origin
int caxWire_MakeHelixAtOrigin(
	double mRadius, ///< Radius of helix
	const caxPoint* pCenter, ///< center point
	const caxVector* pFromVect, ///< start direction
	const caxVector* pAxis, ///< axis direction
	double degrees, ///< degrees of rotation
	double pitch, ///< pitch of the helix
	caxBODY* pWireBdy ///cax body containing the created WF
);

/// make linear
int caxWire_MakeLinearFromPoints(
	caxPointArray* pArray, ///< cax point array
	caxBODY* pWireBdy, ///<cax body containing the wire
	bool  perform_boolean = true
);




/// make straight
int caxWire_MakeStraight(
	caxPoint* pStPnt, 	///< start
	caxVector* pLineVec,///< length+ dir
	int invt,		///< invert
	caxEDGE* pEdge ///<  Edge
);

/// remove wire edges 
int caxWire_RemoveWireEdges(
	caxBODY* pBody, ///< cax body
	const caxENTITY_LIST* caxWireEdges ///< wire edge list

);

int caxWire_RemoveWiresReturnBody(
	caxBODY* pBody,
	const caxENTITY_LIST* caxWireEdges,
	caxBODY* body, bool uniteEdges);

/// unite wires
int caxWire_UniteWires(
	caxENTITY* pWireVp, ///< cax entity
	caxENTITY* pWireVpp,///< cax entity
	int* validProfile ///< returned value
);

int caxWire_MakeWire(
	caxENTITY_LIST* edges,
	caxBODY* body, ///< returned body
	int copy_edges);

int caxWire_CoplanarWires(
	caxENTITY_LIST& edges,
	caxVector& normal,
	caxBODY* body);///< returned wire body

int caxWire_MakeOffsetCurve(
	caxBODY* pWire, /// input wire
	double offset_distance,
	caxVector* pNormal,
	bool retainShape,
	caxBODY* pBody); ///< returned wire body

int caxWire_FilletVertices(
	caxENTITY_LIST* pVerts, ///< cax vertices
	double radius);

/// reverse wires
int caxWire_ReverseWire(
	caxBODY* pWire ///< cax wire Body to reverse
);

/// get length of a  Wire Body
int caxWire_GetLength(
	caxBODY* pWire, double& olength ///< cax wire Body to reverse
);


#endif // caxWire_h