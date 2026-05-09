/*   -*- mode: c++ -*-   */
#ifndef mdlTypeTable_h
#define mdlTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <mdlFacilityTag.h>

extern typArchCompEntry mdlArchEntry();


// The following macros were extracted from the hand-coded mdl_TypeTable.txt

#define TYP_TIX_mdlRepository              ((TYP_FAC_mdl << 16) | 0x1)
// #define TYP_TIX_mdlNonPropKeywordContainer ((TYP_FAC_mdl << 16) | 0x2)
// #define TYP_TIX_mdlNonPropKeyword          ((TYP_FAC_mdl << 16) | 0x3)
// #define TYP_TIX_mdlOptionData              ((TYP_FAC_mdl << 16) | 0x4)
// #define TYP_TIX_mdlCatTag                  ((TYP_FAC_mdl << 16) | 0x5)
// #define TYP_TIX_mdlParameterDictionary     ((TYP_FAC_mdl << 16) | 0x6)
// #define TYP_TIX_mdlParameter               ((TYP_FAC_mdl << 16) | 0x7)
// #define TYP_TIX_mdlParameterRepBase        ((TYP_FAC_mdl << 16) | 0x8)
// #define TYP_TIX_mdlParameterIntRep         ((TYP_FAC_mdl << 16) | 0x9)
// #define TYP_TIX_mdlParameterFloatRep       ((TYP_FAC_mdl << 16) | 0xa)
// #define TYP_TIX_mdlParameterStringRep      ((TYP_FAC_mdl << 16) | 0xb)
// #define TYP_TIX_mdlParameterBoolRep        ((TYP_FAC_mdl << 16) | 0xc)
#define TYP_TIX_mdlExtension               ((TYP_FAC_mdl << 16) | 0xd)
#define TYP_TIX_mdlPropString              ((TYP_FAC_mdl << 16) | 0xe)
#define TYP_TIX_mdlPropDouble              ((TYP_FAC_mdl << 16) | 0xf)
#define TYP_TIX_mdlPropBool                ((TYP_FAC_mdl << 16) | 0x10)
#define TYP_TIX_mdlPropListInt             ((TYP_FAC_mdl << 16) | 0x11)
#define TYP_TIX_mdlPropertyTable           ((TYP_FAC_mdl << 16) | 0x12)
#define TYP_TIX_mdlPropInt                 ((TYP_FAC_mdl << 16) | 0x13)
#define TYP_TIX_mdlProp1DArrayInt          ((TYP_FAC_mdl << 16) | 0x14)
#define TYP_TIX_mdlPropListString          ((TYP_FAC_mdl << 16) | 0x15)
#define TYP_TIX_mdlProp1DArrayListFloat    ((TYP_FAC_mdl << 16) | 0x16)
#define TYP_TIX_mdlPropBoolArray           ((TYP_FAC_mdl << 16) | 0x17)
#define TYP_TIX_mdlPropStringArray         ((TYP_FAC_mdl << 16) | 0x18)
#define TYP_TIX_mdlJaggedArray             ((TYP_FAC_mdl << 16) | 0x19)

#endif
