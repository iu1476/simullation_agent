/*   -*- mode: c++ -*-   */
#ifndef sesKTypeTable_h
#define sesKTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <sesKFacilityTag.h>

extern typArchCompEntry sesKArchEntry();

#define TYP_TIX_sesKViewExtension  ((TYP_FAC_sesK << 16) | 0x1)
#define TYP_TIX_sesKExtensionTable ((TYP_FAC_sesK << 16) | 0x2)
#define TYP_TIX_sesKUserData       ((TYP_FAC_sesK << 16) | 0x3)
#define TYP_TIX_sesKExtensor       ((TYP_FAC_sesK << 16) | 0x4)
#define TYP_TIX_sesKSessionExtension ((TYP_FAC_sesK << 16) | 0x5)

#endif
