#ifndef hdfWriteMapString2Int_h
#define hdfWriteMapString2Int_h

// Begin local includes

#include <hdfWriteMapString2Prim.h>
#include <cowMapString2Int.h>

// End local includes

typedef hdfWriteMapString2Prim<int, cowMapString2Int, cowMapString2IntIT> hdfWriteMapString2Int;

#endif
