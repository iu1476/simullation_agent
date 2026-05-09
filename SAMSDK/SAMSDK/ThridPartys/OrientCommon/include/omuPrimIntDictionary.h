/* -*- mode: c++ -*- */
#ifndef omuPrimIntDictionary_h
#define omuPrimIntDictionary_h
//
// Begin Local Includes
//
#include <clsxcBtree.h>
#include <omuPrimDictionary.h>

CLSxcBTREE_DECL(int, omuPrimitiveCOW, omuPrimitive, Int2PrimitiveCOWmap)
COWBTREEUTILS_DECL(int, omuPrimitiveCOW);

// typedefs

typedef omuPrimDictionary<int> omuPrimIntDictionary;

#endif  // #ifdef omu_PrimStrDictionary_h