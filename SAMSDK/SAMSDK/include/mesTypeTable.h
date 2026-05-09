/*   -*- mode: c++ -*-   */
#ifndef mesTypeTable_h
#define mesTypeTable_h

// Begin local includes
#include <typTypeTables.h>
#include <typArchitecture.h>
#include <mesFacilityTag.h>

#define TYP_TIX_mesEvaluatedMesh       ((TYP_FAC_mes << 16) | 0x0001)
#define TYP_TIX_mesEvaluatedData       ((TYP_FAC_mes << 16) | 0x0002)
#define TYP_TIX_mesDot                 ((TYP_FAC_mes << 16) | 0x0003)
#define TYP_TIX_mesStLine              ((TYP_FAC_mes << 16) | 0x0004)
#define TYP_TIX_mesPlane               ((TYP_FAC_mes << 16) | 0x0005)


extern typArchCompEntry mesArchEntry();


#endif
