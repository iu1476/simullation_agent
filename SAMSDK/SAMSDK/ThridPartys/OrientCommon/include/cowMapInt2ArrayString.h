/* -*- mode: c++ -*- */
#ifndef cowMapInt2ArrayString_h
#define cowMapInt2ArrayString_h

// Begin local includes

#include <cowMap.h>
#include <cowListString.h>
#include <cowList.h>

COWMAP_ITER_DECL(int, cowListString, cowMapInt2ArrayString);

// The following declaration is for an additional cow list since we chose
// to use the cow_Keys and cow_Values methods in a class template rather then
// as function templates.
COWLIST_DECL(cowListString, cowListStringLST);

#endif // cow_MapInt2ArrayString_h
