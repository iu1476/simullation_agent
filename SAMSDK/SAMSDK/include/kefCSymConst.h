#ifndef kefCSymConst_h
#define kefCSymConst_h

// File Name: kefC_SymConst.h
// Description: Definition of symbolic constants used for Engineering Features

// Begin Local Includes
#include <omuPrimEnum.h>

// Static variables
enum kefCBehaviorDefinitionEnum
{
    kefC_NONLINEAR = 0,
    kefC_LINEAR
};
typedef omuPrimEnum<kefCBehaviorDefinitionEnum, 1> kefCBehaviorDefinitionConst;

enum kefCSpringAxisTypeEnum
{
    kefC_NODAL_LINE = 0,
    kefC_FIXED_DOF
};
typedef omuPrimEnum<kefCSpringAxisTypeEnum, 1> kefCSpringAxisTypeConst;

enum kefCUnitsEnum
{
    kefC_TOTAL_MASS = 0,
    kefC_MASS_PER_VOLUME,
    kefC_MASS_PER_AREA,
    kefC_MASS_PER_LENGTH
};
typedef omuPrimEnum<kefCUnitsEnum, 1> kefCUnitsConst;

enum kefCDistributionEnum
{
    kefC_MASS_PROPORTIONAL = 0,
    kefC_VOLUME_PROPORTIONAL
};

typedef omuPrimEnum<kefCDistributionEnum, 1> kefCDistributionConst;

enum kefCDiscreteAdherendEnum
{
    kefC_CONNECTOR_DISCRETE = 0,
    kefC_SPRING_RIGID_SPRING_DISCRETE,
    kefC_RIGID_SPRING_RIGID_DISCRETE
};
typedef omuPrimEnum<kefCDiscreteAdherendEnum, 1> kefCDiscreteAdherendConst;

enum kefCWeightingMethodEnum
{
    kefC_UNIFORM_WEIGHTING_METHOD = 0,
    kefC_LINEAR_WEIGHTING_METHOD,
    kefC_QUADRATIC_WEIGHTING_METHOD,
    kefC_CUBIC_WEIGHTING_METHOD
};
typedef omuPrimEnum<kefCWeightingMethodEnum, 1> kefCWeightingMethodConst;

enum kefCCouplingEnum
{
    kefC_CONTINUUM = 0,
    kefC_STRUCTURAL
};
typedef omuPrimEnum<kefCCouplingEnum, 1> kefCCouplingConst;

enum kefCModelEnum
{
    kefC_MODEL = 0
};
typedef omuPrimEnum<kefCModelEnum, 1> kefCModelConst;

enum kefCDefaultEnum
{
    kefC_DEFAULT = 0
};
typedef omuPrimEnum<kefCDefaultEnum, 1> kefCDefaultConst;

enum kefCAllEnum
{
    kefC_ALL = 0
};
typedef omuPrimEnum<kefCAllEnum, 1> kefCAllConst;

enum kefCWholeSurfaceEnum
{
    kefC_WHOLE_SURFACE = 0
};
typedef omuPrimEnum<kefCWholeSurfaceEnum, 1> kefCWholeSurfaceConst;

enum kefCPointAdherendEnum
{
    kefC_CONNECTOR_POINT_FASTENER = 0,
    kefC_BEAM_MPC_POINT_FASTENER
};
typedef omuPrimEnum<kefCPointAdherendEnum, 1> kefCPointAdherendConst;

enum kefCAttachmentMethodEnum
{
    kefC_FACE_TO_FACE = 0,
    kefC_EDGE_TO_FACE,
    kefC_FACE_TO_EDGE,
    kefC_EDGE_TO_EDGE
};
typedef omuPrimEnum<kefCAttachmentMethodEnum, 1> kefCAttachmentMethodConst;

enum kefCAxisEnum
{
    kefC_AXIS_1 = 0,
    kefC_AXIS_2,
    kefC_AXIS_3
};
typedef omuPrimEnum<kefCAxisEnum, 1> kefCAxisConst;

#endif