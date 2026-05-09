#ifndef clsArrayString_h
#define clsArrayString_h

// Begin local includes

#include <cowCountedHld.h>
#include <clsPTrie.h>
#include <QString>
#include <clsArrayPrim.h>

// End local includes

typedef clsArrayPrimBuffer<QString> clsArrayPrimBufferString;

CLS_PTRIE_DECL(int,clsArrayPrimBufferString,1,clsMapInt2ArrayPrimBufferString);
CLS_PTRIE_ITER_DECL(int,clsArrayPrimBufferString,1,clsMapInt2ArrayPrimBufferStringIT);

typedef cowCountedHld<clsMapInt2ArrayPrimBufferString> clsMapInt2ArrayPrimBufferStringHld;

CLS_ARRAYPRIM_DECL(QString, clsArrayString);

#define CLS_ATTR_ARRAYSTRING(MEMBER) CLS_ATTR_ARRAYPRIM(MEMBER, clsArrayString, cls_ColListStringT)
#define CLS_ATTR_ARRAYSTRING_I(MEMBER) CLS_ATTR_ARRAYPRIM_I(MEMBER, clsArrayString, cls_ColListStringT)

#endif
