/*   -*- mode: c++ -*-   */
#ifndef ptoKTypeTable_h
#define ptoKTypeTable_h

// Begin local includes

#include <typArchitecture.h>
#include <typTypeTables.h>
#include <ptoKFacilityTag.h>

#define TYP_TIX_ptoKPart           ((TYP_FAC_ptoK << 16) | 0x0001)
#define TYP_TIX_ptoKPartRepository ((TYP_FAC_ptoK << 16) | 0x0002)
#define TYP_TIX_ptoKAttribAssignment ((TYP_FAC_ptoK << 16) | 0x0003)
#define TYP_TIX_ptoKBeamOrientation  ((TYP_FAC_ptoK << 16) | 0x0004)
#define TYP_TIX_ptoKPartAttribute    ((TYP_FAC_ptoK << 16) | 0x0005)
#define TYP_TIX_ptoKPartAttributeList ((TYP_FAC_ptoK << 16) | 0x0006)
#define TYP_TIX_ptoKSectionAssignment  ((TYP_FAC_ptoK << 16) | 0x0007)
#define TYP_TIX_ptoKMaterialOrientation  ((TYP_FAC_ptoK << 16) | 0x0008)
#define TYP_TIX_ptoKPartAttributeArrayImpl ((TYP_FAC_ptoK << 16) | 0x0009)

// obsolete
#define TYP_TIX_ptoKPartVarray     ((TYP_FAC_ptoK << 16) | 0x0000)
#define TYP_TIX_ptoKCatRoot        ((TYP_FAC_ptoK << 16) | 0x0000)

extern typArchCompEntry ptoKArchEntry();

#endif
