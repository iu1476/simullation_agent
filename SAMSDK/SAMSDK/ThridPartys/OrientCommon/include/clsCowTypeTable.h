/*   -*- mode: c++ -*-   */
#ifndef clsCowTypeTable_h
#define clsCowTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <clsCowFacilityTag.h>

// Type names slightly irregular, since this is the IO facility for cow
// the names are that of the cow classes
#define TYP_TIX_cowString       ((TYP_FAC_cow << 16) | 0x0001)
#define TYP_TIX_cowListFloat    ((TYP_FAC_cow << 16) | 0x0002)
#define TYP_TIX_cowListUint     ((TYP_FAC_cow << 16) | 0x0003)
#define TYP_TIX_cowListInt      ((TYP_FAC_cow << 16) | 0x0004)
#define TYP_TIX_cowListString   ((TYP_FAC_cow << 16) | 0x0005)
#define TYP_TIX_cowListDouble   ((TYP_FAC_cow << 16) | 0x0006)

extern typArchCompEntry clsCowArchEntry();

#endif
