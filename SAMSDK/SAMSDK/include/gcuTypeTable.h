/*   -*- mode: c++ -*-   */
#ifndef gcuTypeTable_h
#define gcuTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <gcuFacilityTag.h>

#define TYP_TIX_gcuTransform	       ((TYP_FAC_gcu << 16) | 0x0001)
#define TYP_TIX_gcuTransformArray      ((TYP_FAC_gcu << 16) | 0x0002)
#define TYP_TIX_gcuScene               ((TYP_FAC_gcu << 16) | 0x0003)

extern typArchCompEntry gcuArchEntry();


#endif
