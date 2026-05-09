#ifndef clsArrayInt_h
#define clsArrayInt_h

// Begin local includes

#include <cowCountedHld.h>
#include <clsPTrie.h>

#include <clsArrayPrim.h>

// End local includes

typedef clsArrayPrimBuffer<int> clsArrayPrimBufferInt;

CLS_PTRIE_DECL(int,clsArrayPrimBufferInt,1,clsMapInt2ArrayPrimBufferInt);
CLS_PTRIE_ITER_DECL(int,clsArrayPrimBufferInt,1,clsMapInt2ArrayPrimBufferIntIT);

typedef cowCountedHld<clsMapInt2ArrayPrimBufferInt> clsMapInt2ArrayPrimBufferIntHld;

CLS_ARRAYPRIM_DECL(int, clsArrayInt);

#define CLS_ATTR_ARRAYINT(MEMBER) CLS_ATTR_ARRAYPRIM(MEMBER,clsArrayInt,cls_ColListIntT)
#define CLS_ATTR_ARRAYINT_I(MEMBER) CLS_ATTR_ARRAYPRIM_I(MEMBER,clsArrayInt,cls_ColListIntT)

#endif
