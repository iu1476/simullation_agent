/*   -*- mode: c++ -*-   */
#ifndef kfdCTypeTable_h
#define kfdCTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <kfdCFacilityTag.h>

extern typArchCompEntry kfdCArchEntry();

#define TYP_TIX_kfdCField                      ((TYP_FAC_kfdC << 16) | 0x1)
#define TYP_TIX_kfdCAnalyticalFieldContainer   ((TYP_FAC_kfdC << 16) | 0x2)
#define TYP_TIX_kfdCAnalyticalField            ((TYP_FAC_kfdC << 16) | 0x3)
#define TYP_TIX_kfdCExpressionField            ((TYP_FAC_kfdC << 16) | 0x4)
#define TYP_TIX_kfdCDiscreteFieldContainer     ((TYP_FAC_kfdC << 16) | 0x5)
#define TYP_TIX_kfdCDiscreteField              ((TYP_FAC_kfdC << 16) | 0x6)
#define TYP_TIX_kfdCDataTable                  ((TYP_FAC_kfdC << 16) | 0x7)
#define TYP_TIX_kfdCMappedField				   ((TYP_FAC_kfdC << 16) | 0x8)
#define TYP_TIX_kfdCOdbMeshRegionData          ((TYP_FAC_kfdC << 16) | 0x9)
#define TYP_TIX_kfdCCGNSMeshRegionData         ((TYP_FAC_kfdC << 16) | 0xa)
#define TYP_TIX_kfdCH5MeshRegionData           ((TYP_FAC_kfdC << 16) | 0xb)

#endif