/*   -*- mode: c++ -*-   */
#ifndef nexTypeTable_h
#define nexTypeTable_h

// Begin local includes

#include <typArchitecture.h>
#include <nexFacilityTag.h>

extern typArchCompEntry nexArchEntry();

#define TYP_TIX_nexException              ((TYP_FAC_nex << 16) | 0x1)
#define TYP_TIX_nexTextException          ((TYP_FAC_nex << 16) | 0x2)
#define TYP_TIX_nexCommandException       ((TYP_FAC_nex << 16) | 0x3)
#define TYP_TIX_nexAssertException        ((TYP_FAC_nex << 16) | 0x4)
#define TYP_TIX_nexBadCastException       ((TYP_FAC_nex << 16) | 0x5)
#define TYP_TIX_nexExitException          ((TYP_FAC_nex << 16) | 0x6)
#define TYP_TIX_nexInvalidObjException    ((TYP_FAC_nex << 16) | 0x7)
#define TYP_TIX_nexSystemErrorException   ((TYP_FAC_nex << 16) | 0x8)
#define TYP_TIX_nexOutOfMemoryException   ((TYP_FAC_nex << 16) | 0x9)


#endif
