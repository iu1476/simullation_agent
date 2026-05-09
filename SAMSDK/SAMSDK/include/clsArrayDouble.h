#ifndef clsArrayDouble_h
#define clsArrayDouble_h

// Begin local includes

#include <cowCountedHld.h>
#include <clsPTrie.h>

#include <clsArrayPrim.h>

// End local includes

typedef clsArrayPrimBuffer<double> clsArrayPrimBufferDouble;

CLS_PTRIE_DECL(int,clsArrayPrimBufferDouble,1,clsMapInt2ArrayPrimBufferDouble);
CLS_PTRIE_ITER_DECL(int,clsArrayPrimBufferDouble,1,clsMapInt2ArrayPrimBufferDoubleIT);

typedef cowCountedHld<clsMapInt2ArrayPrimBufferDouble> clsMapInt2ArrayPrimBufferDoubleHld;

CLS_ARRAYPRIM_DECL(double, clsArrayDouble);

#define CLS_ATTR_ARRAYDOUBLE(MEMBER) CLS_ATTR_ARRAYPRIM(MEMBER, clsArrayDouble, cls_ColListDoubleT)
#define CLS_ATTR_ARRAYDOUBLE_I(MEMBER) CLS_ATTR_ARRAYPRIM_I(MEMBER, clsArrayDouble, cls_ColListDoubleT)

#endif
