#ifndef clsxpMapInt1DArrayListInt_h
#define clsxpMapInt1DArrayListInt_h

// Begin local includes
#include <clsxp1DArrayListInt.h>
#include <clsxoMap.h>
// End local includes

CLSxoMAP_ITER_DECL(int, clsxp1DArrayListInt, clsxpMapInt1DArrayListInt);


#define CLS_ATTR_xoMapInt1DArrayListInt(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsMap, cls_ColMapInt2ListIntT) 
#define CLS_ATTR_xoMapInt1DArrayListInt_I(MEMBER)AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsMap, cls_ColMapInt2ListIntT)

#endif
