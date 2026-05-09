#ifndef clsArrayUint_h
#define clsArrayUint_h

// Begin local includes

#include <cowCountedHld.h>
#include <clsPTrie.h>
#include <clsArrayPrim.h>

// End local includes

typedef clsArrayPrimBuffer<unsigned int> clsArrayPrimBufferUint;

CLS_PTRIE_DECL(int,clsArrayPrimBufferUint,1,clsMapInt2ArrayPrimBufferUint);
CLS_PTRIE_ITER_DECL(int,clsArrayPrimBufferUint,1,clsMapInt2ArrayPrimBufferUintIT);

typedef cowCountedHld<clsMapInt2ArrayPrimBufferUint> clsMapInt2ArrayPrimBufferUintHld;

CLS_ARRAYPRIM_DECL(unsigned int, clsArrayUint);

#define CLS_ATTR_ARRAYUINT(MEMBER) CLS_ATTR_ARRAYPRIM(MEMBER, clsArrayUint, cls_ColListUintT)
#define CLS_ATTR_ARRAYUINT_I(MEMBER) CLS_ATTR_ARRAYPRIM_I(MEMBER, clsArrayUint, cls_ColListUintT)

#endif
