/* -*- mode: c++ -*- */
#ifndef omuPrimStrDictionary_h
#define omuPrimStrDictionary_h
//
// Begin Local Includes
//
#include <clsxcBtree.h>
#include <omuPrimDictionary.h>

// typedefs
CLSxcBTREE_DECL(QString, omuPrimitiveCOW, omuPrimitive, cowString2PrimitiveMap)
COWBTREEUTILS_DECL(QString, omuPrimitiveCOW);

typedef omuPrimDictionary<QString> omuPrimStrDictionary;

#endif  // #ifdef omu_PrimStrDictionary_h


