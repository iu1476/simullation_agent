/*   -*- mode: c++ -*-   */
#ifndef gmuTypeTable_h
#define gmuTypeTable_h

// Begin local includes

#include <typArchitecture.h>
#include <typTypeTables.h>
#include <gmuFacilityTag.h>

#define TYP_TIX_gmuPlane       ((TYP_FAC_gmu << 16) | 0x0001)
#define TYP_TIX_gmuDot         ((TYP_FAC_gmu << 16) | 0x0002)
#define TYP_TIX_gmuStLine      ((TYP_FAC_gmu << 16) | 0x0003)
#define TYP_TIX_gmuFeature     ((TYP_FAC_gmu << 16) | 0x0004)
#define TYP_TIX_gmuBoolean     ((TYP_FAC_gmu << 16) | 0x0005)

extern typArchCompEntry gmuArchEntry();

#endif