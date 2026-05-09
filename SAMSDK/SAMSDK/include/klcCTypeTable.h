/*   -*- mode: c++ -*-   */
#ifndef klcCTypeTable_h
#define klcCTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <klcCFacilityTag.h>


extern typArchCompEntry klcCArchEntry();


#define TYP_TIX_klcCLoadCase		((TYP_FAC_klcC << 16) | 0x1)
#define TYP_TIX_klcCLoadCaseCont	((TYP_FAC_klcC << 16) | 0x2)
#define TYP_TIX_klcCLoadCaseIMPLSC     ((TYP_FAC_klcC << 16) | 0x3)
#define TYP_TIX_klcCLoadCaseShortcut   ((TYP_FAC_klcC << 16) | 0x4)
#define TYP_TIX_klcCLoadCaseInLoadCaseContShortcut  ((TYP_FAC_klcC << 16) | 0x5)
#define TYP_TIX_klcCLoadCaseContIMPLSC ((TYP_FAC_klcC << 16) | 0x6)
#define TYP_TIX_klcCLoadCaseContShortcut  ((TYP_FAC_klcC << 16) | 0x7)

#endif
