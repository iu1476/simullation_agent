#ifndef hdfWriteListString_h
#define hdfWriteListString_h

///////////////////////////////////////////////////////////////////////////////
//
//
// Description:
//   
// Modification history:
//
////////////////////////////////////////////////////////////////////////// */

// Begin local includes

#include <cowListString.h>
#include <hdfWriteListPrim.h>

// End local includes

typedef hdfWriteListPrim<QString, cowListString> hdfWriteListString;

#endif
