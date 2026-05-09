/*   -*- mode: c++ -*-   */
#ifndef omuTypeTable_h
#define omuTypeTable_h

// Begin local includes


#include <typTypeTables.h>
#include <typArchitecture.h>
#include <omuFacilityTag.h>

#define TYP_TIX_omuTypeErrorException          ((TYP_FAC_omu << 16) | 0x1)
#define TYP_TIX_omuKeywordTypeErrorException   ((TYP_FAC_omu << 16) | 0x2)
#define TYP_TIX_omuArgTypeErrorException       ((TYP_FAC_omu << 16) | 0x3)
#define TYP_TIX_omuArgNumberErrorException     ((TYP_FAC_omu << 16) | 0x4)
#define TYP_TIX_omuKeywordErrorException       ((TYP_FAC_omu << 16) | 0x5)
#define TYP_TIX_omuAttributeErrorException     ((TYP_FAC_omu << 16) | 0x6)
#define TYP_TIX_omuKeyErrorException           ((TYP_FAC_omu << 16) | 0x7)
#define TYP_TIX_omuIndexErrorException         ((TYP_FAC_omu << 16) | 0x8)
#define TYP_TIX_omuRangeErrorException         ((TYP_FAC_omu << 16) | 0x9)
#define TYP_TIX_omuValueErrorException         ((TYP_FAC_omu << 16) | 0xA)
#define TYP_TIX_omuOverflowErrorException      ((TYP_FAC_omu << 16) | 0xB)
#define TYP_TIX_omuNameErrorException          ((TYP_FAC_omu << 16) | 0xC)
#define TYP_TIX_omuZeroDivisionErrorException  ((TYP_FAC_omu << 16) | 0xD)
#define TYP_TIX_omuColorErrorException         ((TYP_FAC_omu << 16) | 0xE) // Obsolete
#define TYP_TIX_omuFontErrorException          ((TYP_FAC_omu << 16) | 0xF)
#define TYP_TIX_omuAccessErrorException        ((TYP_FAC_omu << 16) | 0x10)
#define TYP_TIX_omuPrimitive             ((TYP_FAC_omu << 16) | 0x11)
#define TYP_TIX_omuPrimDictionaryBase    ((TYP_FAC_omu << 16) | 0x12)
#define TYP_TIX_omuPrimIntDictionary     ((TYP_FAC_omu << 16) | 0x13)
#define TYP_TIX_omuPrimStrDictionary     ((TYP_FAC_omu << 16) | 0x14)
#define TYP_TIX_omuPrimList              ((TYP_FAC_omu << 16) | 0x15)
#define TYP_TIX_omuPrimNumber            ((TYP_FAC_omu << 16) | 0x16)
#define TYP_TIX_omuPrimPath              ((TYP_FAC_omu << 16) | 0x17)
#define TYP_TIX_omuPrimString            ((TYP_FAC_omu << 16) | 0x18)
#define TYP_TIX_omuPrimTuple             ((TYP_FAC_omu << 16) | 0x19)
#define TYP_TIX_omuPrimExpr              ((TYP_FAC_omu << 16) | 0x1a)
#define TYP_TIX_omuPrimEnumBase          ((TYP_FAC_omu << 16) | 0x1b)
#define TYP_TIX_omuQueryPathMsg          ((TYP_FAC_omu << 16) | 0x1c)
#define TYP_TIX_omuPrimNone		  ((TYP_FAC_omu << 16) | 0x1d)
#define TYP_TIX_omuPrimWrapper		  ((TYP_FAC_omu << 16) | 0x1e)
#define TYP_TIX_omuPrimType		  ((TYP_FAC_omu << 16) | 0x1f)
#define TYP_TIX_omuPrimSequence	  ((TYP_FAC_omu << 16) | 0x20)
#define TYP_TIX_omuPrimArray	 	  ((TYP_FAC_omu << 16) | 0x21)
#define TYP_TIX_omuPrimComplex		  ((TYP_FAC_omu << 16) | 0x22)
#define TYP_TIX_omuAbaNameErrorException ((TYP_FAC_omu << 16) | 0x23)
#define TYP_TIX_omuGenericTypeErrorException   ((TYP_FAC_omu << 16) | 0x24)
#define TYP_TIX_omuOnOffConst         ((TYP_FAC_omu << 16) | 0x25)
#define TYP_TIX_omuTrueFalseConst     ((TYP_FAC_omu << 16) | 0x26)
#define TYP_TIX_omuYesNoConst         ((TYP_FAC_omu << 16) | 0x27)
#define TYP_TIX_omuGuiAccessErrorException   ((TYP_FAC_omu << 16) | 0x28)
#define TYP_TIX_omuPyObjectWrapper    ((TYP_FAC_omu << 16) | 0x29)
#define TYP_TIX_omuDictPyObjectWrapper    ((TYP_FAC_omu << 16) | 0x2A)
#define TYP_TIX_omuDictIntPyObjectWrapper ((TYP_FAC_omu << 16) | 0x2B)
#define TYP_TIX_omuDictStrPyObjectWrapper ((TYP_FAC_omu << 16) | 0x2C)
#define TYP_TIX_omuPrimDictionary        ((TYP_FAC_omu << 16) | 0x2D)
#define TYP_TIX_omuListPyObjectWrapper   ((TYP_FAC_omu << 16) | 0x2E)
#define TYP_TIX_omuPrimException         ((TYP_FAC_omu << 16) | 0x2F)
#define TYP_TIX_omuPrimTranslatedString  ((TYP_FAC_omu << 16) | 0x30)
#define TYP_TIX_omuPrimBoolean		  ((TYP_FAC_omu << 16) | 0x31)


extern typArchCompEntry omuArchEntry();

#endif
