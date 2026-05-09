// -*- Mode: C++ -*-
#ifndef fspBitmap_h
#define fspBitmap_h
// Begin local includes
#include <g3dBitmap.h>
#include <cowCountedHld.h>
#include <cowBtree.h>

// This class is a bitmap used by fonts.
class fspBitmap : public g3dBitmap
{
public:
    fspBitmap() {}
private:
    fspBitmap(const fspBitmap&);
    void operator=(const fspBitmap&);
};

COWCOUNTEDHLD_DECL(fspBitmap, fspBitmapPtr);
COWBTREE_DECL(uint, fspBitmapPtr, fspBtreeUintBitmapPtr);

#endif