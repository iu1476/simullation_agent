/* -*- mode: c++ -*- */
#ifndef occWire_h
#define occWire_h

//
// Includes
//

// Begin local includes
#include <caxConstants.h>
#include <caxEnum.h>
#include <caxStruct.h>

//
// Constants
//
#ifndef UNUSE_OCC
class TopoDS_Edge;
class TopoDS_Solid;
#endif

class occWire
{

public:
	static void* MakeLinearFromPoints(
		caxPointArray* pArray, 
		bool performBoolean
	); // array of points to connect lines

	static void* MakeCubicSplineFromPoints(
		int,        // number_points,
		caxPoint**,       // array of points to interpolate
		const caxVector&, // start direction
		const caxVector&, // ent direction
		const double);  // fit tolerance

	static void* MakeFromCoedgeInterval(void*,  // coedge
		caxPoint*,  // start point
		caxPoint*);  // end point

	static void* MakeFromCoedge(void*);  // coedge

	static bool IsOpen(void*);      // ACIS coedge on WF

	//static bool SelfIntersects(TopoDS_Solid* bdy);

	static void* MakeArcAtOrigin(double,       // radius,
		caxVector*,        // vector from which to measure arc length
		caxVector*,        // arc normal
		double);       // arc length in degrees,

	static void* MakeHelixAtOrigin(double radius,
		const caxPoint& center,
		const caxVector& from_vector,
		const caxVector& axis,
		double degrees,
		double pitch);

	static void* MakeArcCenteredAtPoint(caxPoint*,        // arc start point
		caxPoint*,        // center point
		caxVector*,        // arc normal
		double);       // arc length in degrees,

	static void* MakeArcCenteredAtPoint(
		void*);        // transformation SPAmatrix

	static TopoDS_Edge MakeStraight(
		caxPoint&, 	// start
		caxVector&,	// length+ dir
		bool
	); //  wire_body

	// static bool MakeEllipse(
	// 	caxPoint& center, caxVector& normal,
	// 	caxVector& mjaxis, bool invert,
	// 	double ratio, double startAngle,
	// 	double endAngle, TopoDS_Edge**);

	// static bool MakeFromEdgesAndPoints(TopoDS_Solid* body_vp,
	// 	bool ProfileIsClosed,
	// 	int nmr_geoms,
	// 	int n_points,
	// 	caxPoint* array,
	// 	bool invert_profile,
	// 	bool check_self_int,
	// 	TopoDS_Edge** curves_vpp,
	// 	TopoDS_Solid** wire_body_vpp);

	static bool CountEntities(void* wire_vp,
		int* face_count,
		int* coedge_count,
		int* vtx_count);

	static bool UniteWires(void* wire_vp,
		void** wire_union_vpp,
		bool* valid_profile);


	static bool CoverWires(void* wire_union_vp);
	/*todo
	static bool CoverNestedPlanarWires(ENTITY_LIST& in_wbs,
		TopoDS_Solid*& out_bdy
	);
	

	static bool MakeOffsetCurve(TopoDS_Solid* given_wire,  // planar wire to be offset  
		double offset_distance,  // distance to offset  
		const caxVector& normal,
		bool filletCorners,
		TopoDS_Solid*& offset_wire);  // returns offset wire  
	
	static TopoDS_Edge* MakeArcEdge(SPAposition,         // center,
		SPAunit_vector,      // arc normal,
		const double,     // radius,
		const double,     // arc length in degrees,
		const caxVector&);   // vector from which to measure arc length
	
	static TopoDS_Edge* GetCoedgeAtStart(TopoDS_Edge* cp);

	static bool MakeCubicSplineEdge(int nmr_pts,
		caxPoint* array,
		caxVector& start_dir,
		caxVector& end_dir,
		bool invert,
		double tol,
		TopoDS_Edge** the_curve);


	static bool MakeFromEdges(ENTITY_LIST& entityList,
		TopoDS_Solid*& body);

	static bool FilletVertices(ENTITY_LIST& verts, double radius);
	
	static bool Reverse(TopoDS_Solid* body);

	static bool Length(TopoDS_Solid* body, double& length);
	*/

};

#endif  // #ifdef occWire_h