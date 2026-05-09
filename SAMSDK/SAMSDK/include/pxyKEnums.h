/* -*- mode: c++ -*- */

#ifndef pxyKEnums_h
#define pxyKEnums_h

// Begin local includes
#include <omuPrimEnum.h>
#include <SMABasPltFilterUtils.h>

enum pxyKSourceEnum
{
    pxyKFROM_ODB = 0,
    pxyKFROM_FILE,
    pxyKFROM_KEYBOARD,
    pxyKFROM_OPERATION,
    pxyKFROM_USER_DEFINED
};

typedef omuPrimEnum<pxyKSourceEnum,1> pxyKSourceTypePE;

enum pxyKLinearizeCompEnum
{
    pxyKMEMBRANE,
    pxyKBENDING,
    pxyKCOMP_NONE
};

typedef omuPrimEnum<pxyKLinearizeCompEnum,1> pxyKLinearizeCompPE;

/*
enum pxyKSmoothEnum
{
        pxyKMOVING_AVERAGE,
        pxyKEXPONENTIAL
};
typedef omuPrimEnum<pxyKSmoothEnum,1> pxyKSmoothPE;
*/

enum pxyKFitEnum
{
        pxyKLINEAR_LEAST_SQUARES,
        pxyKSPLINE_INTERPOLATION,
        pxyKSPLINE_APPROXIMATION
};
typedef omuPrimEnum<pxyKFitEnum,1> pxyKFitPE;

enum pxyKOperationEnum
{
    pxyKADD = 0,
    pxyKSUBTRACT,
    pxyKMULTIPLY,
    pxyKDIVIDE,
    pxyKPOWER,
    pxyKMIN,
    pxyKMAX,
    pxyKAVG,
    pxyKRNG,
    pxyKSRSS,
    pxyKABSOLUTE,
    pxyKUNARY_NEGATIVE,
    pxyKCOS,
    pxyKCOSH,
    pxyKACOS,
    pxyKSIN,
    pxyKSINH,
    pxyKASIN,
    pxyKTAN,
    pxyKTANH,
    pxyKATAN,
    pxyKEXP,
    pxyKLOG,
    pxyKLOG10,
    pxyKSQRT,
    pxyKNORMALIZE,
    pxyKDEG2RAD,
    pxyKRAD2DEG,
    pxyKSMOOTH,
    pxyKSWAP
};

typedef omuPrimEnum<SMABasPlt_InterpolateEnum,1> pxyKInterpolatePE;
typedef omuPrimEnum<SMABasPlt_EndConditionEnum,1> pxyKEndConditionPE;

#endif
