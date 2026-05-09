#ifndef clsTypeTable_h
#define clsTypeTable_h

// Begin local includes
#include <typTypeTables.h>
#include <typArchitecture.h>
#include <clsFacilityTag.h>

extern typArchCompEntry clsArchEntry();

#define TYP_TIX_clsList        ((TYP_FAC_cls << 16) | 0x1)
#define TYP_TIX_clsMap         ((TYP_FAC_cls << 16) | 0x2)
#define TYP_TIX_clsCow         ((TYP_FAC_cls << 16) | 0x3)
#define TYP_TIX_clsDblCol      ((TYP_FAC_cls << 16) | 0x4)
#define TYP_TIX_clsBlob        ((TYP_FAC_cls << 16) | 0x5)
#define TYP_TIX_clsAdo         ((TYP_FAC_cls << 16) | 0x6)
#define TYP_TIX_clsStdStm      ((TYP_FAC_cls << 16) | 0x7)

#endif
