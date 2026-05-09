#ifndef hdfReadMapInt2Int_h
#define hdfReadMapInt2Int_h

// Begin local includes

#include <hdfReadMapInt2Prim.h>
#include <cowMapInt2Int.h>

// End local includes

typedef hdfReadMapInt2Prim<int, cowMapInt2Int, cowMapInt2IntIT> hdfReadMapInt2Int;

#endif
