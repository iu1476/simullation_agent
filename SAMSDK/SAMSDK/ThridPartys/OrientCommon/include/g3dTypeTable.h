/*   -*- mode: c++ -*-   */
#ifndef g3dTypeTable_h
#define g3dTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <g3dFacilityTag.h>

extern typArchCompEntry g3dArchEntry();


#define TYP_TIX_g3dVector              ((TYP_FAC_g3d << 16) | 0x1)
#define TYP_TIX_g3dPoint               ((TYP_FAC_g3d << 16) | 0x2)
#define TYP_TIX_g3dColorErrorException ((TYP_FAC_g3d << 16) | 0x3)
#define TYP_TIX_g3dListPoint           ((TYP_FAC_g3d << 16) | 0x4)


#endif