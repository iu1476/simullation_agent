/*   -*- mode: c++ -*-   */
#ifndef gmeTypeTable_h
#define gmeTypeTable_h

// Begin local includes
#include <typTypeTables.h>
#include <typArchitecture.h>
#include <gmeFacilityTag.h>


#define TYP_TIX_gmeMesh                ((TYP_FAC_gme << 16) | 0x0001)
#define TYP_TIX_gmeReinforcement	((TYP_FAC_gme << 16) | 0x0002)
#define TYP_TIX_gmeReinforcementData	((TYP_FAC_gme << 16) | 0x0003)

extern typArchCompEntry gmeArchEntry();

#endif
