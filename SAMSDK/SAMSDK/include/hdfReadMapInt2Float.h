#ifndef hdfReadMapInt2Float_h
#define hdfReadMapInt2Float_h

// Begin local includes

#include <hdfReadMapInt2Prim.h>
#include <cowMapInt2Float.h>

// End local includes

typedef hdfReadMapInt2Prim<float, cowMapInt2Float, cowMapInt2FloatIT> hdfReadMapInt2Float;

#endif
