/*   -*- mode: c++ -*-   */
#ifndef pyoTypeTable_h
#define pyoTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <pyoFacilityTag.h>

#define TYP_TIX_pyoPythonErrorException          ((TYP_FAC_pyt << 16) | 0x1)
#define TYP_TIX_pyoExpressionException           ((TYP_FAC_pyt << 16) | 0x2)
#define TYP_TIX_pyoPyObjectWrapper               ((TYP_FAC_pyt << 16) | 0x3)

extern typArchCompEntry pyoArchEntry();

#endif