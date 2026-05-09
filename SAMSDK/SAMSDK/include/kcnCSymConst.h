/* -*- mode: c++ -*- */
#ifndef kcnCSymConst_h
#define kcnCSymConst_h

//
// File Name: kcnC_SymConst.h
//
// Description:
//    Definition of symbolic constants used for connector commands

// Begin Local Includes
#include <omuPrimEnum.h>

// Static variables
enum kcnCConnGroundEnum
{
    kcnC_NOT_GROUND = 0,
    kcnC_GROUND
};

enum kcnCOrientationReqEnum
{
    kcnC_ORIENT_IGNORED=0,
    kcnC_ORIENT_OPTIONAL,
    kcnC_ORIENT_REQUIRED
};

enum kcnCCORMEnum
{
    kcnC_CORM_None = 0,
    kcnC_CORM_U1,
    kcnC_CORM_U2,
    kcnC_CORM_U3,
    kcnC_CORM_UR1,
    kcnC_CORM_UR2,
    kcnC_CORM_UR3
};

typedef omuPrimEnum<kcnCConnGroundEnum, 1> kcnCConnGroundConst;
typedef omuPrimEnum<kcnCOrientationReqEnum, 1> kcnCOrientationReqConst;

#endif
