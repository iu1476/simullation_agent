/*   -*- mode: c++ -*-   */
#ifndef bdoTypeTable_h
#define bdoTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <bdoFacilityTag.h>

#define TYP_TIX_bdoTheory              ((TYP_FAC_bdo << 16) | 0x0001)
#define TYP_TIX_bdoEOReference         ((TYP_FAC_bdo << 16) | 0x0002)
#define TYP_TIX_bdoEOReferenceArray    ((TYP_FAC_bdo << 16) | 0x0003)


extern typArchCompEntry bdoArchEntry();


#endif
