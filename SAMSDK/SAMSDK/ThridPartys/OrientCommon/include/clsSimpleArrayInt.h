#ifndef clsSimpleArrayInt_h
#define clsSimpleArrayInt_h

// Begin local includes

#include <clsSimpleArrayPrim.h>

// End local includes

CLS_SIMPLE_ARRAYPRIM_DECL(int, clsSimpleArrayInt);

#define CLS_ATTR_SIMPLE_ARRAYINT(MEMBER) CLS_ATTR_SIMPLE_ARRAYPRIM(MEMBER, clsSimpleArrayInt, cls_ColListIntT)
#define CLS_ATTR_SIMPLE_ARRAYINT_I(MEMBER) CLS_ATTR_SIMPLE_ARRAYPRIM_I(MEMBER, clsSimpleArrayInt, cls_ColListIntT)

#endif
