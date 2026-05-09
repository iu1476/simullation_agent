/* -*- mode: c++ -*- */
#ifndef occEdge_h
#define occEdge_h

//
// Includes
//

// Begin local includes
#include <TopTools_HSequenceOfShape.hxx>
#include <TopoDS_Edge.hxx>
#include <TopoDS_Face.hxx>

#include <caxConstants.h>
#include <caxStruct.h>
#include <caxEnum.h>

// End local includes

// Forward declarations
class gslMatrix;

//
// Constants
//

//
//
//
/**
 * This is the occEdge class
 * It functions as an wrapper for all Coedge related functions
 */

class occEdge
{

public:

	/// Delete the given edge
	static void Delete(const TopoDS_Edge&);

	/// Make a copy of the edge, the edge is independent
	static TopoDS_Edge Copy(const TopoDS_Edge&, bool invert = false);

	/// Get the ending SPAparameter of the edge
	static double GetEndParam(const TopoDS_Edge&); ///< OpenCascade edge

	/// Get the ending SPAparameter of the edge
	static double GetStartParam(const TopoDS_Edge&); ///< OpenCascade edge

	/// Get start and end params in curve space, such that start <= end
	static void GetParams(
		const TopoDS_Edge&, ///<  OpenCascade edge
		double& start, ///<Start parameter
		double& end  ///< End parameter
	);

	/// Returns TRUE if the edge sense is reversed
	static bool IsSenseReversed(void* ed 	///< ACIS edge
	);

	/// Evaluates a SPAposition on the underlying curve given a curve SPAparameter value
	static void EvalPosition(void* face,        ///< ACIS face
		double param,	///< edge parameter
		caxPoint& point	///< 3D point
	);
	/// Evaluates whether a point lies on a curve and returns the closest point
	/// on the edge
	static bool PointContained(TopoDS_Edge* edge,             ///< ACIS edge
		const caxPoint& point,  ///< in point
		caxPoint& outPoint      ///< returned point on edge
	);

	/// Establishes if a given point is inside an edge
	static caxContainment EvalPointIn(void* edge,  ///< ACIS edge
		const caxPoint* pt ///< given point
	);

	/// Evaluates and returns the actual point  on the curve and the curve SPAparameter given a normalized SPAparameter value 
	static void EvalPoint(void* ed,        ///< ACIS edge
		double paramIn,	///< normalized SPAparameter value
		caxPoint* point,	///< returned point
		double& paramOut    ///< returned curve param
	);

	/// Given a point and its guessed pararmeter ,returns the actual point on the curve along with the corrected parameter
	static bool EvalPoint(void* ed,  	///< ACIS edge
		double guess,	///< SPAparameter guess
		const caxPoint& point,	///< 3D point
		double* param	///< SPAparameter value
	);

	/// Evaluate the SPAparameter value of the given point
	static double EvalParam(void* edge,     ///< ACIS edge
		const caxPoint* pt ///< given point
	);

	static void GetUnitTangent(void* ed,         ///< ACIS edge
		double param,	///< edge parameter
		caxVector& tgt	///< 3D point
	);

	/// Creates a cubic spline passing through given array of points and returns pointer
	static bool CreateSpline(caxPoint** ptArray, ///< point array
		int count,	     ///< count
		bool invert,///< invserion flag
		TopoDS_Edge** edges); ///< ACIS edge

/// Creates an ellipse and returns an ACIS edge
// with given center point, major axis vector, radius ratio
///start angle, end angle and unit normal vector
	static bool CreateEllipse(const caxPoint&,        //< center
		const caxVector&,       //< major axis
		double,                  //< radius ratio
		double,                  //< start angle
		double,                  //< end angle
		const caxVector&,       //< unit normal
		TopoDS_Edge**);                 //< ACIS edge

/// Creates a fillet arc across 2 edges
	static bool FilletCurves(TopoDS_Edge* edge1,
		const caxPoint* point1,
		TopoDS_Edge* edge2,
		const caxPoint* point2,
		double radius,
		TopoDS_Edge** arc);

	/// Trim/Extend curve1 to meet curve2
	static bool TrimCurves(TopoDS_Edge* edge1,
		const caxPoint* point1,
		TopoDS_Edge* edge2,
		const caxPoint* point2,
		int withinBounds);

	/* todo
	static bool SplitCurves(
		TopoDS_Edge* edge1,
		SPAposition* point,
		TopoDS_Edge* edge2,
		ENTITY_LIST& newEdges);
	*/

	/// Intersect 2 curves, returns nmr intersections points
	static int IntersectCurves(TopoDS_Edge* edge1,
		TopoDS_Edge* edge2,
		int withinBounds,
		caxPoint*& ptArray);

	static bool EvalFootParam(TopoDS_Edge* the_edge,
		const caxPoint* proj_pt,
		const caxPoint* close_foot_pt,
		caxPoint* pt_on_edge,
		double& foot_param,
		bool use_help_point);

	/// Evaluate Normalized Parameter
	static bool EvalNormalizedParam(TopoDS_Edge* edge,
		double curve_parm, ///< Given curve parameter
		double& normalized_param ///< Return Normalized parameter
	);

	static void Transform(caxEDGE& edge,
		const caxTransform& xform);

	static bool ProjectToPlane(const caxEDGE& edge,                  // in edge
		const caxPoint& point,      // point on plane
		const caxVector& dirn,      // plane normal
		const caxTransform& xformPre,  // pre-transform
		const caxTransform& xformPost, // post-transform
		caxEDGE& projectedEdge);       // out edge

	static void* GetGeometry(void* edge ///< ACIS Edge
	);
	/*
	/// 'Cleans' given list of edges and vertices
	static bool Clean(ENTITY_LIST& edges, ///< List of Edges 
		ENTITY_LIST& verts, ///< List of Vertices
		bool and_verts    ///< Flag
	);

	/// Implementation of above function
	static outcome CleanList_PRIV(ENTITY_LIST& edges,  ///< List of Edges 
		ENTITY_LIST& verts, ///< List of Vertices
		bool and_verts ///<
	);


	static TopoDS_Edge** CreateArray(uint num_sw_coedges ///< Number of edges needed
	);

	/// Utility fxn to take a set of edges and make a single wire
	static bool MakeWire(ENTITY_LIST& edges,
		BODY*& wire_body,
		bool sorted_list,   //whether edges are sorted or not
		bool copy_edges = true);

	/// Utility fxn to take a set of edges and make a single wire
	 ///from them
	 /// returns edges in a loop
	static bool MakeWireEdges(ENTITY_LIST& edges,
		BODY*& wire_body,
		ENTITY_LIST& new_edges,
		bool sorted_list);
	*/

	/// Utility fxn to sort a bunch of edges ane make unbranched wires
	// if fail_reason =1(failed to copy edges)
	//if fail_reason ==2 (failed to create wires)
	//if fail_reason ==3(failed self inetresection tests )
	static bool SortAndMakeWires(
		Handle(TopTools_HSequenceOfShape)& unsorted_edges,
		int& num_wires,
		TopoDS_Shape**& wire_bodies,
		bool copy_edges = true,
		bool check_self_xion = false,
		int* fail_reason = 0
	);

	/*
	static bool RewireCoedgeOnLoop(TopoDS_Edge* pEdge,
		ENTITY_LIST& edges,
		TopoDS_Edge* pCoedge);
	static bool GetAdjacentCoedgesOnLoop(ENTITY_LIST& edges,
		LOOP* pLoop,
		TopoDS_Edge*& pNextCoedge,
		TopoDS_Edge*& pPrevCoedge,
		bool& bStartCoedge);
	static TopoDS_Edge* GetCoedgeOnLoop(TopoDS_Edge* pEdge, LOOP* pLoop);
	static bool GetNewEndVertex(VERTEX*& pVertex,
		TopoDS_Edge* pEdge,
		bool& bOrientation);
	static bool SortEdges(ENTITY_LIST& edges, aci_VarrayInt& orientation);
	static bool FindSinglyConnectedEdges(TopoDS_Edge*, ENTITY_LIST&);

	static int FindCurveSelfIntersections(TopoDS_Edge* iEdge,
		caxPoint*& oPtArray);
private:


	static caxVector EvalTangentOfArc(caxPoint* left,///< Left point of Arc 
		caxPoint* middle,///< Middle pointof Arc
		caxPoint* right  ///< Right point of Arc
	);

	static void MarkEdges(TopoDS_Edge** edges,///< Edges 
		uint count, ///< number of edges
		uint id     ///< Feature Id
	);
*/

};
#endif  // #ifdef occEdge_h
