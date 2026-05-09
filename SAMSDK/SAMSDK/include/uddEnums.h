/* -*- mode: c++ -*- */
#ifndef uddEnums_h
#define uddEnums_h

// Begin local includes
#include <omuPrimEnum.h>
#include <omuPrimTuple.h>
/*todo
#include <SMABasPltFilterUtils.h>
*/

// SECTION: Enums

enum uddXYSourceTypeEnm 
{
    udd_FROM_ODB = 0,
    udd_FROM_ASCII_FILE,
    udd_FROM_KEYBOARD,
    udd_FROM_OPERATION,
    udd_FROM_USER_DEFINED   
};

enum uddXYOperations
{
    udd_ADD,
    udd_SUB,
    udd_MUL,
    udd_DIV,
    udd_MAX,
    udd_MIN,
    udd_RNG,
    udd_AVG,
    udd_POW,
    udd_COM,
    udd_SRSS
};

typedef omuPrimEnum<uddXYSourceTypeEnm,1> uddxySourceTypeEnumConst;
/*todo
typedef omuPrimEnum<SMABasPltInterpolateEnum,2> uddinterpolateConst;
typedef omuPrimEnum<SMABasPltEndConditionEnum,2> uddendConditionConst;
*/

#endif
