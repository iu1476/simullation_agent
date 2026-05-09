/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: ftr_Constants.h
// 
// Description:
//
//    This file contains the defintion of enumeration types used by ftr

#ifndef ftrConstants_h
#define ftrConstants_h


// Begin local includes

#include <omuPrimEnum.h>


// can be used to index in an array
#define TIME_STAMP_COUNT 6

enum ftrTimeStamp {
    anyTS = 0,
    geometryTS,
    datumTS,
    setTS,
    meshTS,
    granularityTS};


// For Parameters types
typedef enum {
    intval,
    doubleval,
    stringval,
    enumval,
    boolval
} ftrParamtype;

typedef omuPrimEnum<ftrParamtype,1> ftrParamTypeConst;

typedef int ftrLockType;

#define ftr_UserLock            (1<<0)
#define ftr_DatabaseLock        (1<<1)
#define ftr_LightweightLock     (1<<2)
#define ftr_InitialStateLock    (1<<3)

#endif  // #ifdef ftr_Constants_h

