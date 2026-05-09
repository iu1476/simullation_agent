#ifndef clsSimpleArrayFloat_h
#define clsSimpleArrayFloat_h

// Begin local includes

#include <clsSimpleArrayPrim.h>

// End local includes

CLS_SIMPLE_ARRAYPRIM_DECL(float, clsSimpleArrayFloat);

#define CLS_ATTR_SIMPLE_ARRAYFLOAT(MEMBER) CLS_ATTR_SIMPLE_ARRAYPRIM(MEMBER, clsSimpleArrayFloat,cls_ColListFloatT)
#define CLS_ATTR_SIMPLE_ARRAYFLOAT_I(MEMBER) CLS_ATTR_SIMPLE_ARRAYPRIM_I(MEMBER, clsSimpleArrayFloat,cls_ColListFloatT)

#endif
