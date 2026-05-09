/* -*- mode: c++ -*- */
#ifndef omuListInterfaceObj_h
#define omuListInterfaceObj_h

// Begin Local Includes

#include <cowList.h>

//
// Forward Declarations
//
class omuInterfaceObj;

//
// This is a list of borrowed pointers. We pray that the holders of these
// objects do not delete them whilst we reference them. We promise we
// won't molest them.
// 
// God forgive me for doing this, but the current Extendable Interface
// Object (with Fragments) design doesn't copy Fragments properly.
//
typedef const omuInterfaceObj* omuInterfaceObjP;
COWLIST_ITER_DECL(omuInterfaceObjP, omuListInterfaceObj);

#endif  // omu_ListInterfaceObj_h
