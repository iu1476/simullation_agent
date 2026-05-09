/*   -*- mode: c++ -*-   */
#ifndef odiCOdmEnum_h
#define odiCOdmEnum_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <utfResEnum.h>
#include <omuPrimEnum.h>
//
// SECTION: Forward declarations
//

// SECTION: Class definition
//
enum odmDataTypeEnm
{
    odm_NONE = 0x00000000,
    odm_SCALAR_TYPE = 0x00000001,
    odm_VECTOR_TYPE = 0x00000002,
    odm_QUATERNION_TYPE = 0x00000004,
    odm_GENERIC_TENSOR_TYPE = 0x00000008
};

enum odmPositionEnm
{
    odm_UNDEFINED_POSITION = 0x00000010,
    odm_NODAL = 0x00000020,
    odm_NODAL_REGION = 0x00000040,
    odm_ELEMENT_INT_POINT = 0x00000080,
    odm_ELEMENT_NODAL = 0x00000100,
    odm_ELEMENT_CENTROID = 0x00000200,
    odm_ELEMENT_FACE = 0x00000400,
    odm_ELEMENT_FACE_NODAL = 0x00000800,
    odm_ELEMENT_EDGE_NODAL = 0x00001000,
    odm_ELEMENT_SURFACE = 0x00002000
};

enum odmComplexEnm
{
    odm_COMPLEX = 0x00004000,
    odm_COMPLEX_PROCESSED = 0x00008000
};

enum odmDataQualifiersEnm
{
    odm_LOCAL_ORIENTATION = 0x00010000,
    odm_ENGINEERING_TENSOR = 0x00020000,
    odm_SURFACE_FIELD = 0x00040000,
    odm_CLAMP_ZERO = 0x00080000,
    odm_AVERAGE = 0x00100000,
    odm_AVERAGE_DISPLAYED_ONLY = 0x00200000,
    odm_COMPUTE_MID_FACE_VALS = 0x00400000
};

enum odmAveragingRegionsEnm
{
    odm_NO_REGION_BOUNDARIES = 0x00800000,
    odm_SECTION_ASSIGNMENT = 0x01000000,
    odm_ELEMENT_SETS = 0x02000000,
    odm_DISPLAY_GROUPS = 0x04000000,
    odm_NO_REGION = 0x08000000
};


const unsigned int odm_DEFAULT_FLAGS = (odm_UNDEFINED_POSITION |
    odm_AVERAGE |
    odm_SECTION_ASSIGNMENT);

const unsigned int odm_TYPE_MASK = (odm_SCALAR_TYPE |
    odm_VECTOR_TYPE |
    odm_QUATERNION_TYPE |
    odm_GENERIC_TENSOR_TYPE);

const unsigned int odm_ELEMENT_LOC_MASK = (
    odm_ELEMENT_INT_POINT |
    odm_ELEMENT_NODAL |
    odm_ELEMENT_CENTROID |
    odm_ELEMENT_FACE |
    odm_ELEMENT_FACE_NODAL |
    odm_ELEMENT_EDGE_NODAL |
    odm_ELEMENT_SURFACE
);

const unsigned int odm_POSITION_MASK = (
    odm_UNDEFINED_POSITION |
    odm_NODAL |
    odm_NODAL_REGION |
    odm_ELEMENT_LOC_MASK);

const unsigned int odm_AVERAGING_MASK = (
    odm_NO_REGION_BOUNDARIES |
    odm_SECTION_ASSIGNMENT |
    odm_ELEMENT_SETS |
    odm_DISPLAY_GROUPS
);

const unsigned int odm_COMPLEX_MASK = (
    odm_COMPLEX |
    odm_COMPLEX_PROCESSED
);

const unsigned int odm_DATA_QUALIFIER_MASK = (
    odm_LOCAL_ORIENTATION |
    odm_ENGINEERING_TENSOR |
    odm_SURFACE_FIELD |
    odm_CLAMP_ZERO |
    odm_AVERAGE |
    odm_AVERAGE_DISPLAYED_ONLY |
    odm_COMPUTE_MID_FACE_VALS
);

enum odmDataRefinementEnm 
{
    odm_INVALID_DATA_TYPE = 0x00000000,
    odm_TENSOR_3D_FULL = 0x00000010,
    odm_TENSOR_3D_SURFACE = 0x00000020,
    odm_TENSOR_2D_SURFACE = 0x00000040,
    odm_TENSOR_3D_PLANAR = 0x00000080,
    odm_TENSOR_2D_PLANAR = 0x00000100,
    odm_COMPONENT_11 = 0x00000200,
    odm_COMPONENT_22 = 0x00000400,
    odm_COMPONENT_33 = 0x00000800,
    odm_COMPONENT_12 = 0x00001000,
    odm_COMPONENT_13 = 0x00002000,
    odm_COMPONENT_23 = 0x00004000,
    odm_INVAR_MAG = 0x00008000,
    odm_INVAR_MISES = 0x00010000,
    odm_INVAR_PRESSURE = 0x00020000,
    odm_INVAR_TRESCA = 0x00040000,
    odm_INVAR_INV3 = 0x00080000,
    odm_INVAR_MAX_PRIN = 0x00100000,
    odm_INVAR_MID_PRIN = 0x00200000,
    odm_INVAR_MIN_PRIN = 0x00400000,
    odm_INVAR_MAX_IN_PRIN = 0x00800000,
    odm_INVAR_MIN_IN_PRIN = 0x01000000,
    odm_INVAR_OUT_PRIN = 0x02000000,
    odm_REBAR = 0x04000000,
    odm_ORIENTATION = 0x08000000,
    odm_3D_SHELL = 0x10000000,
    odm_INVAR_MAX_PRIN_ABS = 0x20000000,
    odm_INVAR_MAX_IN_PRIN_ABS = 0x40000000
};

const unsigned int odm_COMPONENT_MASK = (odm_COMPONENT_11 |
    odm_COMPONENT_22 |
    odm_COMPONENT_33 |
    odm_COMPONENT_12 |
    odm_COMPONENT_13 |
    odm_COMPONENT_23);

const unsigned int odm_INVARIANT_MASK = (
    odm_INVAR_MAG |
    odm_INVAR_MISES |
    odm_INVAR_PRESSURE |
    odm_INVAR_TRESCA |
    odm_INVAR_INV3 |
    odm_INVAR_MAX_PRIN |
    odm_INVAR_MID_PRIN |
    odm_INVAR_MIN_PRIN |
    odm_INVAR_MAX_IN_PRIN |
    odm_INVAR_OUT_PRIN |
    odm_INVAR_MAX_PRIN_ABS |
    odm_INVAR_MAX_IN_PRIN_ABS
);

const unsigned int odm_TENSOR_INVARIANT_MASK = (
    odm_INVAR_MISES |
    odm_INVAR_PRESSURE |
    odm_INVAR_TRESCA |
    odm_INVAR_INV3 |
    odm_INVAR_MAX_PRIN |
    odm_INVAR_MID_PRIN |
    odm_INVAR_MIN_PRIN |
    odm_INVAR_MAX_IN_PRIN |
    odm_INVAR_MIN_IN_PRIN |
    odm_INVAR_OUT_PRIN |
    odm_INVAR_MAX_PRIN_ABS |
    odm_INVAR_MAX_IN_PRIN_ABS
);

const unsigned int odm_TENSOR_TYPE_MASK = (
    odm_TENSOR_3D_FULL |
    odm_TENSOR_3D_SURFACE |
    odm_TENSOR_2D_SURFACE |
    odm_TENSOR_3D_PLANAR |
    odm_TENSOR_2D_PLANAR
);

enum odmComputationMethodEnm 
{
    odm_RAW_DATA,
    odm_EXTRAP_COMPUTE_AVERAGE,
    odm_EXTRAP_AVERAGE_COMPUTE,
    odm_EXTRAP_COMPUTE,
    odm_EXTRAP_COMPUTE_DISCONTINUITIES,
    odm_PRINCIPAL_DATA,
    odm_RESULTANT_DATA,
    odm_EXTRAP_AVERAGE,
    odm_EXTRAP_XFORM_AVERAGE,
    odm_EXTRAP,
    odm_EXTRAP_NO_XFORM
};

enum odmEnvelopeOperatorEnm 
{
    odm_MAX_ABSOLUTE_VALUE,
    odm_MAX_VALUE,
    odm_MIN_VALUE
};

enum odmEnvelopeDataLocationEnm 
{
    odm_ENV_INT_POINT,
    odm_ENV_CENTROID,
    odm_ENV_ELEM_NODAL
};

enum odmPlyResultLocationEnm 
{
    odm_BOTTOM,
    odm_MIDDLE,
    odm_TOP,
    odm_TOP_AND_BOTTOM
};

enum odmSectionPointSchemeEnm 
{
    odm_CATEGORY_BASED,
    odm_PLY_BASED
};

// Needs to be implemented in shp, just putting it here as a reminder
enum shpExtrapolationMethodEnm 
{
    shp_ELEMENT_ORDER,
    shp_LINEAR_ORDER,
    shp_ELEMENT_CENTROID,
    shp_ELEMENT_AVERAGE,
    shp_ELEMENT_FACE,
    shp_CLOSEST_INTEGRATION_POINT,
    shp_MINIMUM_INTEGRATION_POINT,
    shp_MAXIMUM_INTEGRATION_POINT
};
typedef omuPrimEnum<shpExtrapolationMethodEnm, 1> shpExtrapolationMethodEnmPE;


enum odmVectorSetType
{
    odm_VECTORSET_DATASET,
    odm_VECTORSET_DEFORMATION,
    odm_VECTORSET_ROTATION,
    odm_VECTORSET_UNKNOWN
};

odmPositionEnm odiCConvertResToOdm(resOutputPositionEnm resPos);
resOutputPositionEnm odiCConvertOdmToRes(odmPositionEnm odmPos);
odmDataTypeEnm odiCConvertResToOdm(resDataTypeEnm resTyp);
resDataTypeEnm odiCConvertOdmToRes(odmDataTypeEnm odmTyp);

#endif // odiCOdmEnum_h