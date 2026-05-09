/*   -*- mode: c++ -*-   */
#ifndef cnvCTypeTable_h
#define cnvCTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <cnvCFacilityTag.h>

extern typArchCompEntry cnvCArchEntry();

// The following macros were extracted from the hand-coded cnvCTypeTable.txt

#define TYP_TIX_cnvCPostingData		((TYP_FAC_cnvC << 16) | 0x1)
#define TYP_TIX_cnvCViewData		((TYP_FAC_cnvC << 16) | 0x2)
#define TYP_TIX_cnvCTextData		((TYP_FAC_cnvC << 16) | 0x3)
#define TYP_TIX_cnvCLeadData		((TYP_FAC_cnvC << 16) | 0x4)
#define TYP_TIX_cnvCCreateViewData     ((TYP_FAC_cnvC << 16) | 0x5)
#define TYP_TIX_cnvCWindow             ((TYP_FAC_cnvC << 16) | 0x6)

#endif