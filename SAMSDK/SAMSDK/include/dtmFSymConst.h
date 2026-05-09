/* -*- mode: c++ -*- */
#ifndef dtmFSymConst_h
#define dtmFSymConst_h

//
// Begin Local Includes
//
#include <dtmFDatumEnums.h>
#include <omuPrimEnum.h>

typedef omuPrimEnum<dtmFPrincipalPlaneEnm,1>    dtmFPrincipalPlaneConst;
typedef omuPrimEnum<dtmFPrincipalAxisEnm,1>     dtmFPrincipalAxisConst;

#define dtmF_MaxSize 1e15
#define dtmF_MinDetail 1e-5 
//Similar to PART_MIN_DETAIL
//Used to generate default values for offset key ins
#define dtmF_MinAngle -360
#define dtmF_MaxAngle 360

#endif  // #ifdef dtmFSymConst_h

