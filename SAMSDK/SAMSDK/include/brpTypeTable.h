/*   -*- mode: c++ -*-   */
#ifndef brpTypeTable_h
#define brpTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <brpFacilityTag.h>

#define TYP_TIX_brpBlank        	((TYP_FAC_brp << 16) | 0x0001)
#define TYP_TIX_brpEvaluatedGeom	((TYP_FAC_brp << 16) | 0x0002)
#define TYP_TIX_brpEvaluatedDatum	((TYP_FAC_brp << 16) | 0x0003)

extern typArchCompEntry brpArchEntry();

#endif
