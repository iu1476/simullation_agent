#ifndef clsArrayBool_h
#define clsArrayBool_h

// Begin local includes

#include <cowCountedHld.h>
#include <clsPTrie.h>

#include <clsArrayPrim.h>

// End local includes

typedef clsArrayPrimBuffer<bool> clsArrayPrimBufferBool;

CLS_PTRIE_DECL(int,clsArrayPrimBufferBool,1,clsMapInt2ArrayPrimBufferBool);
CLS_PTRIE_ITER_DECL(int,clsArrayPrimBufferBool,1,clsMapInt2ArrayPrimBufferBoolIT);

typedef cowCountedHld<clsMapInt2ArrayPrimBufferBool> clsMapInt2ArrayPrimBufferBoolHld;

CLS_ARRAYPRIM_DECL(bool, clsArrayBool);

#define CLS_ATTR_ARRAYBOOL(MEMBER) CLS_ATTR_ARRAYPRIM(MEMBER, clsArrayBool, cls_ColListBoolT)
#define CLS_ATTR_ARRAYBOOL_I(MEMBER) CLS_ATTR_ARRAYPRIM_I(MEMBER, clsArrayBool, cls_ColListBoolT)

#endif
