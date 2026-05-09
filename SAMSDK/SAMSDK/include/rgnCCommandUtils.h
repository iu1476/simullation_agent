/* -*- mode: c++ -*- */
#ifndef rgnCCommandUtils_h
#define rgnCCommandUtils_h

// Begin Local Includes

#include <rgnCRegion.h>
#include <rgnCRegionPair.h>
// Forward declararion

class omuPrimitive;
class omuPrimTuple;
class rgnCRegionRef;

// Convert the rgnC_Region to an omuPrimitive

omuPrimitive* omuReturnPrim(const rgnCRegion&);
void omuGet(omuPrimTuple& args, rgnCRegion&);

omuPrimitive* omuReturnPrim(const rgnCRegionPair&);
omuPrimitive* omuReturnPrim(const rgnCRegionPairArray&);

#endif