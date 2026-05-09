#ifndef odiCResEnum_h
#define odiCResEnum_h

// Begin local includes
#include <omuPrimEnum.h>
// End local includes

enum resOutputPositionEnm
{
    res_UNDEFINED_POSITION,
    res_UNIQUE_NODAL,
    res_INTEGRATION_POINT,
    res_ELEMENT_FACE,
    res_ELEMENT_NODAL,
    res_WHOLE_ELEMENT,
    res_ELEMENT_CENTROID,
    res_WHOLE_REGION,
    res_WHOLE_PART_INSTANCE,
    res_WHOLE_MODEL,
    res_GENERAL_PARTICLE,
    res_SURFACE_FACET,
    res_SURFACE_NODAL,
    res_ELEMENT_FACE_NODAL,
    res_ELEMENT_EDGE_NODAL,
    res_SURFACE_EDGE,
    res_ELEMENT_FACE_INTEGRATION_POINT, //no summation at visualization   16
    res_SURFACE_INTEGRATION_POINT,      //summation at visualization
    // Add new output positions between SURFACE_EDGE and this comment
    res_NUM_OUTPUT_POSITION
};

typedef omuPrimEnum<resOutputPositionEnm, 1> resOutputPositionEnmPE;

enum resDataTypeEnm
{
    res_ENUMERATION,
    res_BOOL,
    res_INT,
    res_SCALAR,
    res_VECTOR,
    res_MATRIX,
    res_QUATERNION_2D,
    res_QUATERNION_3D,
    res_TENSOR,
    res_TENSOR_3D_FULL,
    res_TENSOR_3D_PLANAR,
    res_TENSOR_3D_SURFACE,
    res_TENSOR_2D_PLANAR,
    res_TENSOR_2D_SURFACE,
    res_ARRAY_1D,
    res_NUM_DATA_TYPE
};

typedef omuPrimEnum<resDataTypeEnm, 1> resDataTypeEnmPE;

enum resMatrixTypeEnm
{
    res_MATRIX_GENERIC,
    res_MATRIX_SYMMETRIC
};

typedef omuPrimEnum<resMatrixTypeEnm, 1> resMatrixTypeEnmPE;

enum resCoordSystemEnm 
{
    res_COORDSYSTEM_PRINCIPAL,
    res_COORDSYSTEM_GLOBAL,
    res_COORDSYSTEM_LOCAL,
    res_COORDSYSTEM_NOT_APPLICABLE,
    res_COORDSYSTEM_USER_SPECIFIED
};

typedef omuPrimEnum<resCoordSystemEnm, 1> resCoordSystemEnmPE;

enum resComponentEnm 
{
    res_COMPONENT_XX,
    res_COMPONENT_YY,
    res_COMPONENT_ZZ,
    res_COMPONENT_XY,
    res_COMPONENT_XZ,
    res_COMPONENT_YZ,
    res_COMPONENT_YX,
    res_COMPONENT_ZX,
    res_COMPONENT_ZY,
    res_COMPONENT_UNDEFINED
};

typedef omuPrimEnum<resComponentEnm, 1> resComponentEnmPE;

enum resInvariantEnm
{
    res_MAX_PRINCIPAL,
    res_MID_PRINCIPAL,
    res_MIN_PRINCIPAL,
    res_MAX_INPLANE_PRINCIPAL,
    res_MIN_INPLANE_PRINCIPAL,
    res_OUTOFPLANE_PRINCIPAL,
    res_MISES,
    res_TRESCA,
    res_PRESSURE,
    res_INV3,
    res_MAGNITUDE,
    res_MAX_PRINCIPAL_ABS,
    res_MAX_INPLANE_PRINCIPAL_ABS,
};

typedef omuPrimEnum<resInvariantEnm, 1> resInvariantEnmPE;

enum resFieldCompletenessEnm
{
    res_FIELD_FULL,
    res_FIELD_PARTIAL,
    res_FIELD_EMPTY
};

typedef omuPrimEnum<resFieldCompletenessEnm, 1> resFieldCompletenessEnmPE;

enum resClampTypeEnm
{
    res_NoClamps,
    res_MinClamp,
    res_MaxClamp,
    res_BothClamps
};

typedef omuPrimEnum<resClampTypeEnm, 1> resClampTypeEnmPE;

enum resStorageTypeEnm
{
    res_FLOAT,
    res_DOUBLE,
    res_INTEGER,
    res_BOOLEAN,
    res_ENUM
};

typedef omuPrimEnum<resStorageTypeEnm, 1> resStorageTypeEnmPE;

enum resLoadBCTypeEnm
{
    res_FIXED_DISPLACEMENT,
    res_FIXED_VELOCITY,
    res_FIXED_ACCELERATION,
    res_X_SYMMETRY,
    res_Y_SYMMETRY,
    res_Z_SYMMETRY,
    res_X_ANTISYMMETRY,
    res_Y_ANTISYMMETRY,
    res_Z_ANTISYMMETRY,
    res_ENCASTRE,
    res_PINNED,
    res_NO_DEFORM,
    res_NO_OVAL,
    res_NO_WARP,
    res_FIXED_TEMPERATURE,
    res_FLUID_CAVITY,
    res_PORE_PRESSURE,
    res_SHELL_TO_SOLID,
    res_CONCENTRATED_LOAD,
    res_DISTRIBUTED_LOAD,
    res_UNDEFINED
};

typedef omuPrimEnum<resLoadBCTypeEnm, 1> resLoadBCTypeEnmPE;

enum resLoadDescriptorEnm
{
    res_NO_LOADTYPE,
    res_BX,
    res_BY,
    res_BZ,
    res_BXNU,
    res_BYNU,
    res_BZNU,
    res_CENT,
    res_CENTRIF,
    res_CORIO,
    res_GRAV,
    res_HP,
    res_P,
    res_PNU,
    res_ROTA,
    res_FOUNDATION,
    res_BF,
    res_BFNU,
    res_FLUX,
    res_FLUX_USER,
    res_FILM,
    res_FILM_USER,
    res_R,
    res_Q,
    res_QD,
    res_QNU,
    res_PORE,
    res_PORE_USER,
    res_EBF,
    res_ES,
    res_CBF,
    res_CS,
    res_BODY_CONC_FLUX,
    res_BODY_CONC_FLUX_USER,
    res_CONC_FLUX,
    res_CONC_FLUX_USER,
    res_PPEN
};

typedef omuPrimEnum<resLoadDescriptorEnm, 1> resLoadDescriptorEnmPE;


enum resPairEnm
{
    res_PAIR_NONE,
    res_REAL_IMAGINARY,
    res_MAGNITUDE_PHASE
};

typedef omuPrimEnum<resPairEnm, 1> resPairEnmPE;


enum resComplexDisplayEnm
{
    res_REAL,
    res_IMAGINARY,
    res_COMPLEX_MAGNITUDE,
    res_COMPLEX_PHASE,
    res_COMPLEX_VAL_AT_ANGLE
};

typedef omuPrimEnum<resComplexDisplayEnm, 1> resComplexDisplayEnmPE;

enum resSectionResultsEnm
{
    res_USE_BOTTOM,
    res_USE_TOP,
    res_USE_BOTTOM_AND_TOP,
    res_USE_ENVELOPE
};

typedef omuPrimEnum<resSectionResultsEnm, 1> resSectionResultsEnmPE;

#endif