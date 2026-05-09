/*   -*- mode: c++ -*-   */
#ifndef smgTypeTable_h
#define smgTypeTable_h

// Begin local includes

#include <typArchitecture.h>
#include <typTypeTables.h>
#include <smgFacilityTag.h>

#define TYP_TIX_smgScene              ((TYP_FAC_smg << 16) | 0x0001)
#define TYP_TIX_smgCompositeScene     ((TYP_FAC_smg << 16) | 0x0002)

extern typArchCompEntry smgArchEntry();

#endif