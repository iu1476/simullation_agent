/* -*- mode: c++ -*- */
#ifndef cowMapString2ListDouble_h
#define cowMapString2ListDouble_h

// Begin local includes

#include <cowMap.h>
#include <QString>
#include <cowListDouble.h>

COWMAP_ITER_DECL(QString, cowListDouble, cowMapString2ListDouble);

// The following declaration is for an additional cow list since we chose
// to use the cow_Keys and cow_Values methods in a class template rather then
// as function templates.

COWLIST_DECL(cowListDouble, cowListDoubleLST);

#endif // cow_MapString2ListInt_h
