/*   -*- mode: c++ -*-   */
#ifndef dtuTypeTable_h
#define dtuTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <dtuFacilityTag.h>

extern typArchCompEntry dtuArchEntry();

#define TYP_TIX_dtuDatum                 ((TYP_FAC_dtu << 16) | 0x1)
#define TYP_TIX_dtuDatumContainer        ((TYP_FAC_dtu << 16) | 0x2)
#define TYP_TIX_dtuDatumAxis             ((TYP_FAC_dtu << 16) | 0x3)
#define TYP_TIX_dtuDatumCsys             ((TYP_FAC_dtu << 16) | 0x4)
#define TYP_TIX_dtuDatumPlane            ((TYP_FAC_dtu << 16) | 0x5)
#define TYP_TIX_dtuDatumPoint            ((TYP_FAC_dtu << 16) | 0x6)
#define TYP_TIX_dtuDynamicDatumCsys      ((TYP_FAC_dtu << 16) | 0x7)
#define TYP_TIX_dtu6dofNodeDatumCsys     ((TYP_FAC_dtu << 16) | 0x8)
#define TYP_TIX_dtuNodesPackage          ((TYP_FAC_dtu << 16) | 0x9)

#endif
