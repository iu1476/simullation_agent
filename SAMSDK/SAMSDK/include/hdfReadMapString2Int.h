#ifndef hdfReadMapString2Int_h
#define hdfReadMapString2Int_h

// Begin local includes

#include <hdfReadMapString2Prim.h>
#include <cowMapString2Int.h>

// End local includes

typedef hdfReadMapString2Prim<int, cowMapString2Int, cowMapString2IntIT> hdfReadMapString2Int;

#endif
