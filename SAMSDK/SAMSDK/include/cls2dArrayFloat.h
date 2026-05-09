#ifndef cls2dArrayFloat_h
#define cls2dArrayFloat_h


#include <cls2dArrayPrim.h>
#include <clsArrayFloat.h>

// End local includes

CLS2DARRAYPRIM_DECL(float, cls2dArrayFloat);

#define CLS_ATTR_2DARRAYFLOAT(MEMBER) CLS_ATTR_2DARRAYPRIM(MEMBER, cls2dArrayFloat, cls_ColList2DFloatT)
#define CLS_ATTR_2DARRAYFLOAT_I(MEMBER) CLS_ATTR_2DARRAYPRIM_I(MEMBER, cls2dArrayFloat, cls_ColList2DFloatT)

#endif
