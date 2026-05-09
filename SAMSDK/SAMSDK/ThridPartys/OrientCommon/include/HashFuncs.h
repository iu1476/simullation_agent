/* -*- mode: c++ -*- */
#ifndef HashFuncs_h
#define HashFuncs_h

//
// Includes
//

// Begin local includes

#include <qglobal.h>

//
// Forward Declarations
//

typedef void* voidP;

template <class Key>
uint HashValue (const Key& key, uint range);

// simple one for void*
uint HashValue (const voidP& key, uint range);

// simple one for uint
uint HashValue (const uint& key, uint range);

#endif  // #ifdef HashFuncs_h



