/*   -*- mode: c++ -*-   */
#ifndef rgnCTypeTable_h
#define rgnCTypeTable_h

// Begin local includes

#include <typArchitecture.h>
#include <typTypeTables.h>
#include <rgnCFacilityTag.h>

#define TYP_TIX_rgnCRegion		((TYP_FAC_rgnC << 16) | 0x0001)
#define TYP_TIX_rgnCPropRegionList	((TYP_FAC_rgnC << 16) | 0x0002)
#define TYP_TIX_rgnCSetData            ((TYP_FAC_rgnC << 16) | 0x0003)
#define TYP_TIX_rgnCSubsetData         ((TYP_FAC_rgnC << 16) | 0x0004)
#define TYP_TIX_rgnCSetDataShortcut    ((TYP_FAC_rgnC << 16) | 0x0005)
#define TYP_TIX_rgnCSetDataInSetDataListShortcut  ((TYP_FAC_rgnC << 16) | 0x0006)
#define TYP_TIX_rgnCSetDataIMPLSC      ((TYP_FAC_rgnC << 16) | 0x0007)
#define TYP_TIX_rgnCSubsetDataShortcut ((TYP_FAC_rgnC << 16) | 0x0008)
#define TYP_TIX_rgnCSubsetDataInSubsetDataListShortcut  ((TYP_FAC_rgnC << 16) | 0x0009)
#define TYP_TIX_rgnCSubsetDataIMPLSC   ((TYP_FAC_rgnC << 16) | 0x000a)
#define TYP_TIX_rgnCSubsetDataListShortcut  ((TYP_FAC_rgnC << 16) | 0x000b)
#define TYP_TIX_rgnCSubsetDataListInSetDataShortcut  ((TYP_FAC_rgnC << 16) | 0x000c)
#define TYP_TIX_rgnCSubsetDataListIMPLSC  ((TYP_FAC_rgnC << 16) | 0x000d)
#define TYP_TIX_rgnCSetDataListShortcut  ((TYP_FAC_rgnC << 16) | 0x000e)
#define TYP_TIX_rgnCSetDataListIMPLSC  ((TYP_FAC_rgnC << 16) | 0x000f)
#define TYP_TIX_rgnCRegionPair         ((TYP_FAC_rgnC << 16) | 0x0010)
#define TYP_TIX_rgnCRegionPairArray    ((TYP_FAC_rgnC << 16) | 0x0011)
#define TYP_TIX_rgnCRegionList  	((TYP_FAC_rgnC << 16) | 0x0012)

extern typArchCompEntry rgnCArchEntry();

#endif