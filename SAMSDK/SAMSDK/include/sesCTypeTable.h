/*   -*- mode: c++ -*-   */
#ifndef sesCTypeTable_h
#define sesCTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <sesCFacilityTag.h>

extern typArchCompEntry sesCArchEntry();


// The following macros were extracted from the hand-coded sesCTypeTable.txt

#define TYP_TIX_sesCDisplayOptions	((TYP_FAC_sesC << 16) | 0x1)
#define TYP_TIX_sesCVpContext		((TYP_FAC_sesC << 16) | 0x2)
#define TYP_TIX_sesCPickGC		((TYP_FAC_sesC << 16) | 0x3)


#endif
