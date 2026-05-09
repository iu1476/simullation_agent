#ifndef cls2dArrayDouble_h
#define cls2dArrayDouble_h

// Begin local includes

#include <cls2dArrayPrim.h>
#include <clsArrayDouble.h>

// End local includes

CLS2DARRAYPRIM_DECL(double, cls2dArrayDouble);

#define CLS_ATTR_2DARRAYDOUBLE(MEMBER) CLS_ATTR_2DARRAYPRIM(MEMBER, cls2dArrayDouble, cls_ColList2DDoubleT)
#define CLS_ATTR_2DARRAYDOUBLE_I(MEMBER) CLS_ATTR_2DARRAYPRIM_I(MEMBER, cls2dArrayDouble, cls_ColList2DDoubleT)

#endif
