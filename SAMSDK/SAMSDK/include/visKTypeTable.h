/*   -*- mode: c++ -*-   */
#ifndef visKTypeTable_h
#define visKTypeTable_h

// Begin local includes

#include <typArchitecture.h>
#include <visKFacilityTag.h>

#define TYP_TIX_visKScene               ((TYP_FAC_visK << 16) | 0x0001)
#define TYP_TIX_visKSpectrum            ((TYP_FAC_visK << 16) | 0x0002)
#define TYP_TIX_visKUserSpectrum        ((TYP_FAC_visK << 16) | 0x0004)
#define TYP_TIX_visKBuiltInSpectrum     ((TYP_FAC_visK << 16) | 0x0008)

extern typArchCompEntry visKArchEntry();

#endif
