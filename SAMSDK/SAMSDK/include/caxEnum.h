/* -*- mode: c++ -*- */
#ifndef caxEnum_h
#define caxEnum_h

// Begin local includes
/*
#include <cax_Constants.h>
*/
#ifndef logical
#define logical int

#ifndef FALSE
#define FALSE 0
#endif

#ifndef TRUE
#define TRUE 1
#endif

#endif

#define cax_PART_CONTEXT 0
#define cax_ASSEMBLY_CONTEXT 1

// use defines since enum is platform dependent
// bit offset for computation of persistent id
// bit 0 to 19 are the base id of component
// room for 1,048,576 comps of each type

// bit 20 is the context where the feature was created
// bit 21 to 31 are the feature id
// room for 2,048 features

#define cax_FEATURE_OFFSET 		21
#define cax_MASKED_FEATURE_OFFSET 	20

#define cax_BASE_ID_MASK 		0xFFFFF

#define cax_FEATURE_CONTEXT_MASK 	0x1000
#define cax_PART_MASK 			0x0000
#define cax_ASSEMBLY_MASK 		0x100000

#define cax_VERTEX_MASK 0x0000
#define cax_COEDGE_MASK 0x4000
#define cax_FACE_MASK 0x8000
#define cax_CELL_MASK 0xC000

// names should change to cax_SIMPLIFY etc. keeping hlr_* name for the time being
#define hlr_SIMPLIFY                  0x000000001
#define hlr_STITCH                    0x000000010
#define hlr_RECOMPUTE                 0x000000100
#define hlr_INVERT                    0x000001000
#define hlr_CHECK                     0x000010000
#define hlr_STITCH_TOL                0x000100000
#define hlr_MERGE_REDUNDANT_FACES     0x001000000

enum caxBlendType
{
	cax_ROUND,
	cax_CHAMFER
};

enum caxBodyPrecision 
{
	cax_BDYPRECISE_UNKNOWN = 0,
	cax_PRECISE,
	cax_TOLERANT
};

enum caxBoolOp {
	cax_ADDITION,
	cax_DIFFERENCE,
	cax_INTERSECTION,
	cax_STITCH,
	cax_IMPRINT
};

enum caxComponentType
{
	cax_VERTEXCOMP,
	cax_COEDGECOMP,
	cax_FACECOMP,
	cax_CELLCOMP,
	cax_IPCOMP,
	cax_INVALIDCOMP

};

enum caxContainment 
{
	cax_CONTAINMENT_IN,
	cax_CONTAINMENT_OUT,
	cax_CONTAINMENT_ON
};

enum caxCurveType 
{
	cax_CRVTYP_UNKNOWN,
	cax_HKS_LINE,
	cax_HKS_ELLIPSE,
	cax_HKS_LSPLINE,
	cax_HKS_VIRTUAL_CURVE
};


enum caxDatumType
{
	cax_INVALIDDATUMTYPE = -1,
	cax_ANYDATUMTYPE = 0,
	cax_POINTDATUMTYPE,
	cax_AXISDATUMTYPE,
	cax_PLANEDATUMTYPE,
	cax_COORDSYSDATUMTYPE
};

enum caxDistortionControl
{
	cax_DISTCTRL_UNKNOWN = 0,
	cax_DISTCTRL_ON = 1,
	cax_DISTCTRL_OFF = 2,
	cax_DEFAULT_DISTCTRL = 3
};

enum caxEdgeType
{
	cax_CONVEX,
	cax_CONCAVE,
	cax_FLAT,
	cax_COMPLEX,
	cax_ET_UNKNOWN
};

enum caxElemDeletion
{
	cax_ELEM_DELETION_UNKNOWN = 0,
	cax_ELEM_DELETION_ON = 1,
	cax_ELEM_DELETION_OFF = 2,
	cax_DEFAULT_ELEM_DELETION = 3
};

enum caxElemLibrary
{
	cax_LIB_UNKNOWN = 0,
	cax_STD = 1,
	cax_EXP = 2,
	cax_STD_EXP = 3,
	cax_CFD = 4
};

enum caxElemCtrlPType
{
	cax_LQH_TYPE = 0,
	cax_TW_TYPE = 1,
	cax_TET_TYPE = 2
};

enum caxFaceQuality
{
	cax_QUALITY_UNKNOWN = 0,
	cax_QUALITY_BAD,
	cax_QUALITY_GOOD
};

enum caxFeatureStatus
{
	cax_FEATUREACTIVE = 0,
	cax_FEATURESUPPRESSED
};

enum caxFlip
{
	cax_FLIP_NONE = 0,
	cax_FLIP_FORWARD,
	cax_FLIP_BACKWARD,
	cax_FLIP_AROUND
};

enum caxGeneratorType
{
	cax_TRANSITION_VERT,
	cax_INTERSECT_VERT,
	cax_TRANSITION_EDGE,
	cax_INTERSECT_EDGE,
	cax_SWEPT_EDGE,
	cax_SPLIT_EDGE,
	cax_TRANSITION_FACE,
	cax_SWEPT_FACE,
	cax_SPLIT_FACE,
	cax_FROM_GEOM,
	cax_FROM_BLEND,
	cax_FROM_OFFSET,
	cax_FROM_PRIMITIVE,
	cax_GT_UNKNOWN
};

enum caxGeomOrder
{
	cax_ORDER_UNKNOWN = 0,
	cax_FIRSTORDER = 1,
	cax_SECONDORDER = 2
};

enum caxGMType 
{
	cax_INVALID,
	cax_SOLID_GM,
	cax_SG_GM,
	cax_WF_GM,
	cax_MIXED_GM
};

enum caxHourglassControl {
	cax_HRGLSCTRL_UNKNOWN = 0,
	cax_RELAXSTIFFNESS = 1,
	cax_STIFFNESS = 2,
	cax_VISCOUS = 3,
	cax_COMBINED = 4,
	cax_ENHANCED = 5,
	cax_DEFAULT_HRGLS = 6
};


enum caxIPRules
{
	cax_IP_RULE1,
	cax_IP_RULE2,
	cax_IP_RULE3,
	cax_IP_RULE4,
	cax_IP_RULE5,
	cax_IP_RULE_TANG
};


enum caxKinematicSplit 
{
	cax_KINESPLIT_UNKNOWN = 0,
	cax_AVERAGESTRAIN = 1,
	cax_ORTHOGONAL = 2,
	cax_CENTROID = 3
};

enum caxLoopType
{
	cax_LOOP_UNKNOWN,
	cax_LOOP_PERIPHERY,
	cax_LOOP_HOLE,
	cax_LOOP_SEPARATION,
	cax_LOOP_U_SEPARATION,
	cax_LOOP_V_SEPARATION,
	cax_LOOP_UV_SEPARATION
};

enum caxMeshAlgorithm 
{
	cax_MALGORITHM_UNKNOWN = 0,
	cax_MEDIALAXIS = 1,
	cax_ADVFRONT = 2,
	cax_OLDTETALGORITHM = 3,
	cax_NEWTETALGORITHM = 4
};

enum caxMeshTechnique
{
	cax_MTECH_UNKNOWN = 0,
	cax_FREE = 1,
	cax_MAP = 2,
	cax_SWEEPREV = 3,
	cax_UNMESHABLE = 4,
	cax_AUTOCOMPUTE = 5, // This is never assigned to geometry it is added to
						// facilitate mapping within the symbolic constant.
	cax_BOTTOMUP
};

enum caxMeshTransition 
{
	cax_MTRANS_UNKNOWN = 0,
	cax_MINIMUMTRANS = 1,
	cax_DEFAULTTRANS = 2
};

enum caxAllowStructAlg 
{
	cax_ALLOW_STRUCT_ALG_UNKNOWN = 0,
	cax_ALLOW_STRUCT_ALG = 1,
	cax_DISALLOW_STRUCT_ALG = 2
};

enum caxMeshTopology
{
	cax_MTOPO_UNKNOWN = 0,
	cax_LINETOPO = 1,
	cax_TRITOPO = 2,
	cax_QUADTOPO = 3,
	cax_QUADTRITOPO = 4,
	cax_TETTOPO = 5,
	cax_WEDGETOPO = 6,
	cax_HEXTOPO = 7,
	cax_HEXWEDGETOPO = 8,

	// THE FOLLOWING FLAGS ARE TEMPORARY
	// TO CARRY US THROUGH THE CHANGE

	cax_QUADHEXTRANS = 9,
	cax_NOTRANS = 10,
	cax_TRIPRISMTRANS = 11,
	cax_TRITET = 12

};

enum caxMigrationType 
{
	cax_SPLIT_VOLATILE,
	cax_SPLIT_COPY,
	cax_SPLIT_CUSTOM,
	cax_MERGE_VOLATILE,
	cax_MERGE_STABLE,
	cax_MERGE_EXPAND,
	cax_MERGE_CUSTOM
};

enum caxPartPropKind 
{
	cax_PART_PROPERTY_NONE = 0,
	cax_PART_PROPERTY_SEED = 1,
	cax_DEL_PART_PROPERTY_SEED = 2
};

enum caxPartTheoryItem
{
	cax_AXISYM,
	cax_THREE_D,
	cax_TWO_D,
	cax_DEFORMABLE,
	cax_DISCRETE_RIGID,
	cax_ANALYTIC_RIGID,
	cax_SPECIAL_CASE,
	cax_EULERIAN
};

enum caxPropertyKind
{
	cax_PROPERTY_NONE = 0,
	cax_PROPERTY_LOAD,
	cax_PROPERTY_SECTION,
	cax_PROPERTY_EDGE_SEED,
	cax_PROPERTY_BOUNDARY_CONDITION,
	cax_PROPERTY_ELEMENT,
	cax_PROPERTY_MESH,
	cax_PROPERTY_MAPRGN,
	cax_PROPERTY_SWPRGN,
	cax_PROPERTY_DEL_EDGE_SEED,
	cax_PROPERTY_ELEM_GEOM_SENSE,
	cax_PROPERTY_SOFTEN,
	cax_PROPERTY_SEAM_CRACK,
	cax_PROPERTY_DEL_SEAM_CRACK,
	cax_PROPERTY_GEOM_THICKNESS,
	cax_PROPERTY_THICKNESS_TOP_BOT
};

enum caxSeedCreator
{
	cax_SDCREATOR_UNKNOWN = 0,
	cax_USERCREATOR = 1,
	cax_SYSTEMCREATOR = 2
};

enum caxSeedStatus
{
	cax_SDSTATUS_UNKNOWN = 0,
	cax_SEEDFREE = 1,
	cax_SEEDFINER = 2,
	cax_SEEDFIXED = 3
};

enum caxSeedType
{
	cax_SDTYPE_UNKNOWN = 0,
	cax_SEEDBYNUMBER = 1,
	cax_SEEDBYSIZE = 2,
	cax_SEEDBIASED = 3,
	cax_SEEDEXPLICIT = 4,
	cax_SEEDPART = 5
};

enum caxSeedBiasMethod
{
	cax_SDBIAS_UNKNOWN = 0,
	cax_SEEDBIASSINGLE = 1,
	cax_SEEDBIASDOUBLE = 2
};

enum caxSoAccuracy
{
	cax_SACCURACY_UNKNOWN = 0,
	cax_SOACCURACYON = 1,
	cax_SOACCURACYOFF = 2
};

enum caxSplineSurfType
{
	cax_SPLTYPE_UNKNOWN = 0,
	cax_REVOLVE_SPL_TYPE = 1,
	cax_RBB_SPL_TYPE = 2,
	cax_EXTRUDE_SPL_TYPE = 3,
	cax_SWEEP_SPL_TYPE = 4
};

enum caxStressRate
{
	cax_STRESSRATE_UNKNOWN = 0,
	cax_POLAR = 1,
	cax_SPIN = 2
};

enum caxSurfaceType
{
	cax_HKS_UNKNOWN,
	cax_HKS_PLANE,
	cax_HKS_CONE,
	cax_HKS_SPHERE,
	cax_HKS_TORUS,
	cax_HKS_SPLINE,
	cax_HKS_VIRTUAL_SURFACE
};

enum caxTangentCondition
{
	cax_NONE = 0,
	cax_NORMAL,
	cax_RADIAL,
	cax_SPECIFY
};

enum caxVirtTopoStatus 
{
	cax_V_T_UNKNOWN = 0,
	cax_V_T_SOFT = 1,
	cax_V_T_CHILD = 2,
	cax_V_T_SUPPORTING = 3
};

enum caxObjectType 
{
	cax_UNSPECIFIED_TYPE = -1,
	cax_BODY_TYPE = 0,
	cax_POINT_TYPE,
	cax_LUMP_TYPE,
	cax_CURVE_TYPE,
	cax_WIRE_TYPE,
	cax_PCURVE_TYPE,
	cax_SHELL_TYPE,
	cax_SRUFACE_TYPE,
	cax_SUBSHELL_TYPE,
	cax_ELLIPSE_TYPE,
	cax_FACE_TYPE,
	cax_STRAIGHT_TYPE,
	cax_LOOP_TYPE,
	cax_SPHERE_TYPE,
	cax_COEDGE_TYPE,
	cax_CONE_TYPE,
	cax_EDGE_TYPE,
	cax_PLANE_TYPE,
	cax_VERTEX_TYPE,
	cax_TORUS_TYPE,
	cax_SPLINE_TYPE,
	cax_TRANSFORM_TYPE,
	cax_INTCURVE_TYPE,
	cax_MESHSURF_TYPE,
	cax_ATTRIB_TYPE,
	cax_COMPCURVE_TYPE,
	cax_TCOEDGE_TYPE
};

enum caxObjectLevel 
{
	cax_DEFAULT_LEVEL = 0,
	cax_ATTRIB_LEVEL = 1,
	cax_BODY_LEVEL = 1,
	cax_CURVE_LEVEL = 1,
	cax_COEDGE_LEVEL = 1,
	cax_CO2PCURVE_LEVEL = 1,
	cax_EDGE_LEVEL = 1,
	cax_FACE_LEVEL = 1,
	cax_LOOP_LEVEL = 1,
	cax_LUMP_LEVEL = 1,
	cax_POINT_LEVEL = 1,
	cax_PCURVE_LEVEL = 1,
	cax_SHELL_LEVEL = 1,
	cax_SRUFACE_LEVEL = 1,
	cax_SUBSHELL_LEVEL = 1,
	cax_WIRE_LEVEL = 1,
	cax_TRANSFORM_LEVEL = 1,
	cax_VERTEX_LEVEL = 1,

	cax_CONE_LEVEL = 2,
	cax_ELLIPSE_LEVEL = 2,
	cax_INTCURVE_LEVEL = 2,
	cax_MESHSURF_LEVEL = 2,
	cax_PLANE_LEVEL = 2,
	cax_SPHERE_LEVEL = 2,
	cax_SPLINE_LEVEL = 2,
	cax_STRAIGHT_LEVEL = 2,
	cax_TORUS_LEVEL = 2

};

enum caxParentType
{
	cax_VERTEX_PARENT,
	cax_COEDGE_PARENT,
	cax_FACE_PARENT,
	cax_UNKNOWN_PARENT
};


enum caxDebugType 
{
	cax_NO_DEBUG = 0,
	cax_GENERAL_DEBUG = 1,
	cax_DETAILED_DEBUG = 2,
	cax_SPECIFIC_DEBUG = 3,
	cax_OVERKILL_DEBUG = 4,
	cax_PRINT = 5
};

enum caxClashType 
{
	cax_CLASH_UNKNOWN = 0,
	cax_CLASH_NONE = 1,
	cax_CLASH_UNCLASSIFIED = 2,
	cax_CLASH_COI_INSIDE = 3,
	cax_CLASH_COI_OUTSIDE = 4,
	cax_CLASH_AINB = 5,
	cax_CLASH_BINA = 6,
	cax_CLASH_TOUCH = 7,
	cax_CLASH_INTERLOCK = 8
};


enum caxThicknessAssignMethod 
{
	cax_USE_MAGNITUDE = 0,
	cax_USE_GEOMETRY = 1,
	cax_USE_SECTION = 2,
	cax_MIXED_METHOD = 3,
	cax_NO_THICKNESS = 4
};

enum caxThicknessCreator 
{
	cax_ASSIGN_TOOL = 0,
	cax_OFFSET_OP = 1,
	cax_EXTEND_OP = 2,
	cax_AUTO_MIDSURFACE = 3,
	cax_UNKNOWN_CREATOR = 4
};

//add
#include <omuPrimEnum.h>

typedef omuPrimEnum<caxHourglassControl, 1> caxHourglassControlConst;
typedef omuPrimEnum<caxElemLibrary, 1> caxElemLibraryConst;

#endif //cax_Enum_h