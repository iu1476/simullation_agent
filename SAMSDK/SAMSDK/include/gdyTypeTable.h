/*   -*- mode: c++ -*-   */
#ifndef gdyTypeTable_h
#define gdyTypeTable_h

// Begin local includes

#include <typArchitecture.h>
#include <typTypeTables.h>
#include <gdyFacilityTag.h>

#define TYP_TIX_gdyReinforcement       ((TYP_FAC_gdy << 16) | 0x0001)
#define TYP_TIX_gdyReinforcementArray  ((TYP_FAC_gdy << 16) | 0x0002)
#define TYP_TIX_gdyScene               ((TYP_FAC_gdy << 16) | 0x0003)
#define TYP_TIX_gdyBaseScene           ((TYP_FAC_gdy << 16) | 0x0004)

extern typArchCompEntry gdyArchEntry();


#endif