#ifndef odbTypeTable_h
#define odbTypeTable_h

// Begin local includes
#include <typTypeTables.h>
#include <typArchitecture.h>
#include <odbFacilityTag.h>

extern typArchCompEntry odbArchEntry();


#define TYP_TIX_odbException ((TYP_FAC_odb << 16 ) | 0x1)
#define TYP_TIX_odbApiExtension  ((TYP_FAC_odb << 16) | 0x2)
#define TYP_TIX_odbSection  ((TYP_FAC_odb << 16) | 0x3)

#endif
