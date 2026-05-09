/* -*- mode: c++ -*- */
#ifndef omuSymConst_h
#define omuSymConst_h

//
// Begin Local Includes
//
#include <omuPrimBool.h>

enum omuBoolSelectEnum
{
    omu_BoolSelectOnOff,
    omu_BoolSelectTrueFalse
};

//
// Symbolic Constants 
//

typedef omuPrimEnum<omuBoolSelectEnum,1> omuBoolSelectConst;

// BOOL
typedef omuPrimBool<2> omuOnOffConst;

#endif  // #ifdef omu_SymConst_h
