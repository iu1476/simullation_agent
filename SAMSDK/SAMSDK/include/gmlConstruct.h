/* -*- mode: c++ -*- */
#ifndef gmlConstruct_h
#define gmlConstruct_h

//
// Includes
//
#include <QElapsedTimer>

// Begin local includes
#include <caxEnum.h>
#include <gmlToolGeomVarray.h>
#include <gmlGeometricModelVarray.h>
#include <gmlInstanceGC.h>
#include <caxCoedgeMpTable.h>
#include <gslListTransform.h>
#include <omuVarrayInt.h>
#include <gslPoint.h>
#include <gslVector.h>

// End local includes

//
// Forward Declarations
//

template <class T> class omuObjVarray;
class gmlGeometricComponent;
typedef omuObjVarray<gmlGeometricComponent> gmlListComponent;

class gmlGeometricModel;
class gmlToolGeometry;
class gmlCellGI;
class gmlFaceGI;
class gmlCoedgeGI;
class gmlVertexGI;
class caxSweepOptions;
class gmlToolGeometry;
class caxBody;

//
// Constants
//

//
// Class definition
//




class gmlConstruct
{

	friend class gmlConstructInit;

public:




	// static queries and set
	static bool Success();

	static void Merge() {
		merge_ = 1;
	}

	static void DoNotMerge() {
		merge_ = 0;
	}

	static double GetCPUTime() {
		return cpu_time_;
	}

	// mixed constructors
		/// Boolean on existing geometric model

	//With caxBODY
	static bool Boolean(
		caxBODY* pCaxtoolBdy,
		gmlGeometricModel& blank,
		caxBoolOp operation, ///< caxADDITION, caxDIFFERENCE
		bool, ///< regular =true, not regular= false
		bool recreate = true,
		bool clean_boundaries = true);

	//With caxBODY
	static bool Boolean(
		caxBODY* pCaxtoolBdy,
		gmlToolGeometry& blank,
		caxBoolOp operation, ///< caxADDITION, caxDIFFERENCE
		bool, ///< regular =true, not regular= false 
		bool remove_seams = true);

	/// remove the wire edges from the body
	static bool RemoveWireEdges(
		gmlGeometricModel* blank,
		const gmlListComponent& edges);

	static bool RemoveWires(gmlGeometricModel* blank,
		const gmlListComponent& edges,
		caxBODY* rBody,
		int& nRemoved, bool uniteedges);

	static bool RemoveWireEdges(gmlGeometricModel* blank,
		caxBODY* rBody,
		int& nRemoved, bool uniteedges);
	static bool RemoveAttachments(gmlGeometricModel* blank,
		caxBODY* rBody,
		int& nRemoved);

	/// Combine, assume no Boolean needed
	static gmlToolGeometry* Combine(
		gmlToolGeometry& tool,
		gmlToolGeometry& blank);
	///combine, assume no boolean
	static bool Combine(caxBODY& caxToolbody, caxBODY& caxBlankbody);

	/// Construct solid
	static gmlGeometricModel* Cuboid(
		const double, ///< width
		const double, ///< length
		const double); ///< height

		/// Construct solid
	static gmlGeometricModel* Conoid(
		const double,     ///< height
		const double,     ///< radius in x direction at base
		const double,     ///< radius in y direction at base
		const double    ///< radius in x direction at top
	);


	/// Construct solid
	static gmlToolGeometry* SweepAlong1(
		gmlToolGeometry&,
		const gslPoint* profile_handle_p,
		const gmlToolGeometry& sweep_path,
		const gslVector& xvec,
		const caxSweepOptions& misc_sweep_options
	);

	/// Construct solid
	static gmlToolGeometry* SweepAlong2(
		gmlToolGeometry&,
		const gmlToolGeometry& sweep_path,
		const caxSweepOptions& misc_sweep_options
	);

	/// Construct solid
	static gmlToolGeometry* Loft(gmlToolGeometry** sections,
		int numSketches,
		const gslVector* tangents,
		const double* tanfactors,
		gslPoint** mapCurves,
		int numMaps,
		bool is_solid = true
	);


	///Loft
	static gmlToolGeometry* NewLoft(
		int numSections,
		gmlListComponent*& sections,
		bool is_solid,
		caxTangentCondition startcon,
		double start_angle,
		double start_mag,
		caxTangentCondition endcon,
		double end_angle,
		double end_mag
	);

	static gmlToolGeometry* NewLoft(
		int numSections,
		gmlListComponent*& sections,
		bool is_solid,
		int numPaths,
		gmlListComponent*& paths,
		bool virtual_guides
	);

	static gmlGeometricModel* PreviewLoft(
		int numSections,
		gmlListInstanceGC*& sections,
		bool is_solid,
		caxTangentCondition startcon,
		double start_angle,
		double start_mag,
		caxTangentCondition endcon,
		double end_angle,
		double end_mag
	);

	static gmlGeometricModel* PreviewLoft(
		int numSections,
		gmlListInstanceGC*& sections,
		bool is_solid,
		int numPaths,
		gmlListInstanceGC*& paths,
		bool virtual_guides
	);


	static bool CheckValidLoftPath(int numSections,
		gmlListInstanceGC*& sections,
		gmlListInstanceGC& path);




	/// Blend on existing solid
	static gmlGeometricModel* BlendEdges(
		gmlListComponent&,         ///< coedge(s) on SLD to be blended
		double,                     ///< constant radius (or chamfer range)
		caxBlendType blend_type,   ///< round or chamfer
		bool = false);              ///< blend tangent continuous connected seq.


	static gmlGeometricModel* MidPointSubdivide(
		const gmlCellGI& this_cell,
		const gmlVertexGI** cnvx_vertices,
		int no_cnvx_vxs,
		caxCoedgeMpTable** coedge_mid_pt_array,
		int no_mid_pts);

	/// Pattern?
	static bool RotationalPattern(
		gmlToolGeometry* tp, ///< Entity to be patterned(will be part of pattern)
		gslVector axis,   ///< Axis about which pattern is formed
		gslPoint p1,      ///< Pointt on axis
		double pattern_angle, ///< Angle between rotated pattern entities, can be +ve or -ve
		int num_patterned = 1, ///< Number of entities in pattern
		double pitch = 0.0, ///< Optional pitch for helical patterns
		bool regular_booleans = true  ///< use false for non regular booolean
	);

	// Note profile alignment point and path are already assumed to be transformed..
	static bool Align(gmlToolGeometry& profile, const gmlToolGeometry& path,
		gslPoint alignement_point, const gslMatrix* profile_transform_matrix);

	///
	/// Creates a shell whose boundary is defined by the given wire
	/// and whose surface is coincident with the given face, if the face is
	/// NULL it tries to fit a plane o/w a spline.
	/// The face transform is NOT taken into account.
	static gmlToolGeometry* ShellCoverWire(
		///</gmlShellGeometry::MkSgCoverWire(
		gmlToolGeometry& wireframe,
		const gmlFaceGI* this_face = NULL);


	///     Sweep a chain/loop of coedges (a planar profile) along 
	///     a given vector to generate a SG.
	///
	///     Limitations:
	///     The coedges to be swept (the profile) must be connected to
	///     form an open or closed chain with no branches.  They must
	///     also belong to the same body.  The coedges in the array
	///     must follow a chain or loop order, although each individual
	///     coedge may have any sense.
	static gmlToolGeometry* ShellSweepAlongVector(
		///<gmlShellGeometry::gmlShellGeometry(
		const gmlCoedgeGI** const sw_coedges_arr,   ///< array of coedges to be swept (the profile)
		int num_sw_coedges,                        ///< number of coedges to be swept
		gslMatrix profile_xform,             ///< transform of the profile
		const gslVector sw_path);                   ///< vector defining the sweep path

///     Creates a shellconsisting of a single face which is
///     bounded by N boundary CoedgeGIs ( 3 <= N ).
///
///     The coedges MUST be input in a loop order, although the sense of
///     each coedge need not follow the loop sense.
///
///     The transform, if supplied, will be applied to the resulting patch.
	static gmlToolGeometry* ShellFromCoedges(
		///<gmlShellGeometry::gmlShellGeometry(
		gmlToolGeomVarray& edges,
		gslMatrix xform); ///< the transform to be applied

	static gmlToolGeometry* ShellFromCoedges(
		//gmlShellGeometry::gmlShellGeometry(
		const gmlCoedgeGI** const boundaries_cgipp,  ///< coedges bounding the patch
		const qint8 num_edges,                         ///< no. of coedges
		gslMatrix xform);                     ///< the transform to be applied
///     Constructor. Sweep a chain/loop of coedges (a planar profile) along 
///     a single coedge to generate a SG.
///
///     Limitations: a) The coedges to be swept (the profile) must be connected to
///                     form an open or closed chain with no branches.  They must
///                     also belong to the same body.  The coedges in the array
///                     must follow a chain or loop order, although each individual
///                     coedge may have any sense.
///                  b) The start point of path must be perpendicular to the profile.
///                  c) The start point of path must be in-plane with the profile.
///
	static gmlToolGeometry* ShellSweepEdges(
		const gmlCoedgeGI** const,///< array of coedges to be swept (the profile)
		int,                     ///< number of coedges to be swept
		gslMatrix,                ///< profile transform
		const gmlCoedgeGI*,       ///< coedge defining the sweep path
		gslMatrix,                ///< path transform
		bool);                    ///< if TRUE the sweep will begin from the start vertex of path coedge


///     Constructor. Create a shell which splits faces between 2 points.
///     The split follows that of a minimal path.  A splitting shell
///     is created which will be a 4-sided patch bounded by 2 straight
///     edges at the end points and 2 edges offset from the minimal path.
///
///     This is intended to be more robust than the function above which
///     takes as input an extra mid point.
///
///     The construction will take account of any transforms attached to the
///     given face, such that the new shell will be in the world co-ord system.
	static gmlToolGeometry* ShellSplitBetweenPoints(
		///<gmlShellGeometry::gmlShellGeometry(
		const gmlGeometricModel& gmodel,        ///< owner of target face
		const gmlFaceGI** faces,             // the faces to be split
		const uint num_faces,
		gslPoint* start,                        ///< start pt, in the face model's co-ords
		gslPoint* end);                          ///< end pt, in the face model's co-ords

///     Constructor. Create a shell which splits faces between 2 points.
///     The split follows that of a minimal path.  A splitting shell
///     is created which will be a 4-sided patch bounded by 2 straight
///     edges at the end points and 2 edges offset from the minimal path.
///
///     This is intended to be more robust than the function above which
///     takes as input an extra mid point.
///
///     The construction will take account of any transform supplied,
///     such that the new shell will be in the world co-ord system.
	static gmlToolGeometry* ShellSplitBetweenPoints(
		///<gmlShellGeometry::gmlShellGeometry(
		gmlFaceGI** faces,             // the faces to be split
		const uint num_faces,
		gslMatrix face_xform,            ///< transform to be applied
		gslPoint* start,                        ///< start pt, in the face model's co-ords
		gslPoint* end);                         ///< end pt, in the face model's co-ords


// Create a shell cutting tool defined by the given parameters
	static gmlToolGeometry* ShellSplitPointsAndNormal(gslPoint* start,
		gslPoint* end,
		gslVector* normal,
		double depth_of_tool);


	///     Constructor. Create a shellwhich splits a face between 2 edge points.
	///     The split will be a curved path orthogonal to the two given edges
	///     at the given points.  A splitting shell
	///     is created which will be a 4-sided patch, bounded by 2 straight
	///     edges at the end points, and 2 edges offset from the curved path.
	///
	///     The construction will take account of any transforms attached to the
	///     given gmodel, such that the new shell will be in the world co-ord system.
	static gmlToolGeometry* ShellSplit2Edges(
		//gmlShellGeometry::gmlShellGeometry(
		const gmlGeometricModel& gmodel,          ///< gm of the given face
		const gmlFaceGI& face,                    ///< the face to be split
		const gmlCoedgeGI& coedge1,               ///< 1st coedge, must bound the face
		const gmlCoedgeGI& coedge2,               ///< 2nd coedge, must bound the face
		double edge1_param,                    ///< curve param for edge1
		double edge2_param);                    ///< curve param for edge2

///     Constructor. Create a shellwhich splits a face between 2 edge points.
///     The split will be a curved path orthogonal to the two given edges
///     at the given points.  A splitting shell
///     is created which will be a 4-sided patch, bounded by 2 straight
///     edges at the end points, and 2 edges offset from the curved path.
///
///     The construction will take account of any transforms supplied,
///     such that the new shell will be in the world co-ord system.
	static gmlToolGeometry* ShellSplit2Points(
		///</gmlShellGeometry::gmlShellGeometry(
		const gmlFaceGI& face,                    ///< the face to be split
		gslMatrix face_xform,              ///< the face transform
		const gmlCoedgeGI& coedge1,               ///< 1st coedge, must bound the face
		const gmlCoedgeGI& coedge2,               ///< 2nd coedge, must bound the face
		double edge1_param,                        ///< curve param for edge1
		double edge2_param);                        ///< curve param for edge2


	static gmlToolGeometry* GetIntersectionWireBody(
		const gmlFaceGI* ipFaceToSlice, ///< face
		gmlToolGeometry* ipFaceBodyToSliceWith,
		const gslVector* ipToolNormal = NULL); ///< face normal
///the face normal should not be NULL for planar faces



	static gmlToolGeometry* GetFaceFaceIntersectionWireBody(gmlFaceGI* ipToolFace,
		gmlFaceGI* ipBlankFace);

	///     Constructor. Creates a shellconsisting of a single conical face
	static gmlToolGeometry* ShellConical(
		///<gmlShellGeometry::gmlShellGeometry(
		const gslPoint& center,
		const gslVector& normal,
		const gslVector& major,
		const double radius_ratio,
		const double sin_angle,
		const double cos_angle,
		const double st_angle,
		const double end_angle,
		const double height);

	///    Constructor. Creates a shellconsisting of a single spherical face
	static gmlToolGeometry* ShellSpherical(
		///<gmlShellGeometry::gmlShellGeometry(
		const gslPoint& center,
		const gslVector& latitude,
		const gslVector& longitude,
		const double radius,
		const double start_lat,
		const double end_lat,
		const double start_lon,
		const double end_lon);

	///     Constructor. Creates a shellfrom the given faces
	static gmlToolGeometry* ShellFromFaces(
		//gmlShellGeometry::gmlShellGeometry(
		qint8 num_faces,
		const gmlFaceGI** the_faces,
		const gslMatrix face_transforms[]);

	// Construct wire
	static gmlToolGeometry* WireFromCoedges(gmlListComponent& iCoEdges);

	// Construct wire
	static gmlToolGeometry* WireLinear(gslArrayPoint linPnts, bool _perform_boolean);


	// Construct wire
	static gmlToolGeometry* WireTwoPoints(
		const gslPoint* start,
		const gslPoint* end);

	// Construct wire
	static gmlToolGeometry* WireSpline(
		//gmlWireframe::gmlWireframe(
		const int number_points,
		gslPoint** point_array,
		const gslVector* start_vec,
		const gslVector* end_vec,
		const double fitol,
		bool smooth_closed);

	// create fillet at vertices in 3D wires
	static gmlGeometricModel* FilletVertices(gmlListComponent&, ///<list of vertices connected to wires
		double); ///< constant radius 

// Construct wire
	static gmlToolGeometry* WireArcFromRadius(
		//gmlWireframe::gmlWireframe(
		const double radius,
		const gslVector& from_vector,
		const gslVector& normal,
		const double degrees);

	// Construct wire
	static gmlToolGeometry* WireHelix(
		//gmlWireframe::gmlWireframe(
		const double radius,             ///< radius of helix
		const gslPoint& center,	       ///<center of helix
		const gslVector& from_vector,   ///< vector from which angle is measured(start of helix)
		const gslVector& normal,        ///< axis of helix
		const double degrees,	       ///< Total angle twisted by helix CCW is positive
		double pitch);	               ///<Pitch of helix      

  // Construct wire
	static gmlToolGeometry* WireArcFromCenter(
		//gmlWireframe::gmlWireframe(
		const gslPoint& startpoint,
		const gslPoint& center,
		const gslVector& normal,
		const double degrees = 360.);


	/// perform a boolean operation on the given bodies and return the
	/// result
	static gmlToolGeometry* MergeBodies(
		const gmlGeometricModelVarray& gms,
		const gslListTransform& xforms,
		bool regular,                 ///< regular boolean or non-regular
		omuVarrayInt& nonMergedBodies); ///< body ids that were not merged

	static gmlToolGeometry* SubtractBodies(
		const gmlGeometricModel* baseGM,
		const gslMatrix& baseXform,
		const gmlGeometricModelVarray& gmsToSubtract,
		const gslListTransform& xforms,
		omuVarrayInt& nonSubtractedBodies, ///< bodies that were not subtracted
		bool keepIntersections);

	/// Split a body containing multiple lumps into multiple bodies
	static int SplitIntoLumps(
		const gmlGeometricModel* original, ///< original  
		gmlToolGeomVarray& splits); ///< single-lumped bodies



private:
	//functions
	static void Init();

	// noone should create these objects
	gmlConstruct() {}
	~gmlConstruct() {}

private:
	//data
	static int success_;

	static double cpu_time_;

	static int merge_;
};

class gmlConstructInit
{

	friend class gmlConstruct;
	// create one of these on the stack at the beginning of each
	// gmlConstruct::XXX function
	//
	gmlConstructInit();
	~gmlConstructInit();

private:
	/* todo
	QElapsedTimer   timer_;
	*/
};
#endif