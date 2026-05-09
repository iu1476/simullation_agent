#ifndef clsArrayFloat_h
#define clsArrayFloat_h

#include <cowCountedHld.h>
#include <clsPTrie.h>

#include <clsArrayPrim.h>

// End local includes

typedef clsArrayPrimBuffer<float> clsArrayPrimBufferFloat;

CLS_PTRIE_DECL(int,clsArrayPrimBufferFloat,1,clsMapInt2ArrayPrimBufferFloat);
CLS_PTRIE_ITER_DECL(int,clsArrayPrimBufferFloat,1,clsMapInt2ArrayPrimBufferFloatIT);

typedef cowCountedHld<clsMapInt2ArrayPrimBufferFloat> clsMapInt2ArrayPrimBufferFloatHld;

CLS_ARRAYPRIM_DECL(float, clsArrayFloat);

#define CLS_ATTR_ARRAYFLOAT(MEMBER) CLS_ATTR_ARRAYPRIM(MEMBER, clsArrayFloat, cls_ColListFloatT)
#define CLS_ATTR_ARRAYFLOAT_I(MEMBER) CLS_ATTR_ARRAYPRIM_I(MEMBER, clsArrayFloat, cls_ColListFloatT)

#endif
