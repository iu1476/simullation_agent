/*   -*- mode: c++ -*-   */
#ifndef dtmCTypeTable_h
#define dtmCTypeTable_h

// Begin local includes

#include <typArchitecture.h>
#include <typTypeTables.h>
#include <dtmCFacilityTag.h>

#define TYP_TIX_dtmCDatumRef          ((TYP_FAC_dtmC << 16) | 0x0001)
#define TYP_TIX_dtmCDatumRefList      ((TYP_FAC_dtmC << 16) | 0x0002)

extern typArchCompEntry dtmCArchEntry();


#endif
