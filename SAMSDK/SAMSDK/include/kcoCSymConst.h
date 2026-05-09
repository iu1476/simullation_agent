/*   -*- mode: c++ -*-   */
#ifndef kcoCSymConst_h
#define kcoCSymConst_h

///////////////////////////////////////////////////////////////////////////////
//
// Enumerated values and symbolic constants for constraints
//

// Begin local includes

#include <omuPrimEnum.h>

// Enums

enum kcoCPosToleranceEnm
{
    kcoC_POSTOLERANCE_COMPUTED,
    kcoC_POSTOLERANCE_SPECIFIED
};

typedef omuPrimEnum<kcoCPosToleranceEnm,1> kcoCPosToleranceConst;

enum kcoCDefaultOrValueEnm
{
    kcoC_DEFAULT,
    kcoC_SPECIFIED
};

typedef omuPrimEnum<kcoCDefaultOrValueEnm,1> kcoCDefaultOrValueConst;

enum kcoCInfluenceRadiusEnm
{
    kcoC_WHOLE_SURFACE
};

typedef omuPrimEnum<kcoCInfluenceRadiusEnm,1> kcoCInfluenceRadiusConst;

enum kcoCCouplingTypeEnm
{
    kcoC_KINEMATIC,
    kcoC_DISTRIBUTING,
    kcoC_STRUCTURAL
};

typedef omuPrimEnum<kcoCCouplingTypeEnm,1> kcoCCouplingTypeConst;

enum kcoCWeightingMethodEnm
{
    kcoC_UNIFORM,
    kcoC_LINEAR,
    kcoC_QUADRATIC,
    kcoC_CUBIC
};

typedef omuPrimEnum<kcoCWeightingMethodEnm,1> kcoCWeightingMethodConst;


enum kcoCTieConstraintEnforcementEnm
{
    kcoCSOLVER_DEFAULT,
    kcoCNODE_TO_SURFACE,
    kcoCSURFACE_TO_SURFACE
};

typedef omuPrimEnum<kcoCTieConstraintEnforcementEnm,1> kcoCTieConstraintEnforcementConst;


enum kcoCEmbeddedToleranceEnm
{
    kcoCTOL_ABSOLUTE,
    kcoCTOL_FRACTIONAL,
    kcoCTOL_BOTH
};

typedef omuPrimEnum<kcoCEmbeddedToleranceEnm,1> kcoCEmbeddedToleranceConst;

enum kcoCMPCTypeEnum
{
    kcoCBEAM_MPC,
    kcoCELBOW_MPC,
    kcoCPIN_MPC,
    kcoCLINK_MPC,
    kcoCTIE_MPC,
    kcoCUSER_MPC
};
typedef omuPrimEnum<kcoCMPCTypeEnum,1> kcoCMPCTypeConst;

enum kcoCUserModeEnum
{
    kcoCDOF_MODE_MPC,
    kcoCNODE_MODE_MPC
};
typedef omuPrimEnum<kcoCUserModeEnum,1> kcoCUserModeConst;
#endif
