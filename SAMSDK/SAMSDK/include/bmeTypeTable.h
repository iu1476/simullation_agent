/*   -*- mode: c++ -*-   */
#ifndef bmeTypeTable_h
#define bmeTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <bmeFacilityTag.h>

#define TYP_TIX_bmeMesh                ((TYP_FAC_bme << 16) | 0x0001)
#define TYP_TIX_bmeElementClass        ((TYP_FAC_bme << 16) | 0x0002)
#define TYP_TIX_bmeNodeData            ((TYP_FAC_bme << 16) | 0x0003)
#define TYP_TIX_bmeElementData         ((TYP_FAC_bme << 16) | 0x0004)
// Entry 0x0005 was obsoleted.
#define TYP_TIX_bmeElemClassVarray     ((TYP_FAC_bme << 16) | 0x0006)
// Entry 0x0007 was obsoleted.
// Entry 0x0008 was obsoleted.
#define TYP_TIX_bmeElemCtrlParams      ((TYP_FAC_bme << 16) | 0x0009)
#define TYP_TIX_bmeElementClassList    ((TYP_FAC_bme << 16) | 0x000a)
#define TYP_TIX_bmeAdoMesh             ((TYP_FAC_bme << 16) | 0x000b)
#define TYP_TIX_bmeBlkBitVect            ((TYP_FAC_bme << 16) | 0x000c)

extern typArchCompEntry bmeArchEntry();

#endif
