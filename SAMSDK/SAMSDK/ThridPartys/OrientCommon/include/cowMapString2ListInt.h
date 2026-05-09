/* -*- mode: c++ -*- */
#ifndef cowMapString2ListInt_h
#define cowMapString2ListInt_h

// Begin local includes

#include <cowMap.h>
#include <QString>
#include <cowListInt.h>

COWMAP_ITER_DECL(QString, cowListInt, cowMapString2ListInt);

// The following declaration is for an additional cow list since we chose
// to use the cow_Keys and cow_Values methods in a class template rather then
// as function templates.

COWLIST_DECL(cowListInt, cowListIntLST);

#endif // cow_MapString2ListInt_h
