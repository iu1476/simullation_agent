/*   -*- mode: c++ -*-   */
#ifndef asoKTypeTable_h
#define asoKTypeTable_h

// Begin local includes
#include <typTypeTables.h>
#include <typArchitecture.h>
#include <asoKFacilityTag.h>

#define TYP_TIX_asoKAssembly		((TYP_FAC_asoK << 16) | 0x0001)
#define TYP_TIX_asoKAssemblyRepository ((TYP_FAC_asoK << 16) | 0x0002)

extern typArchCompEntry asoKArchEntry();

#endif




