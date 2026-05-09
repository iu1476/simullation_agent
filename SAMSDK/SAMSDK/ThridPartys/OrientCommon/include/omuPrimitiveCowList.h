/* -*- mode: c++ -*- */
#ifndef omuPrimitiveCowList_h
#define omuPrimitiveCowList_h

//
// Begin Local Includes
#include <omuPrimitive.h>
#include <cowArrayCOW.h>
#include <clsxcList.h>

// typedefs
COWARRAYCOW2_DECL(omuPrimitive, cowVirtual);
CLSxcLIST_ITER_DECL(omuPrimitiveCOW, omuPrimitive, omuPrimitiveCowList);
CLSxcLIST_DECL(omuPrimitiveCOW, omuPrimitive, omuPrimitiveCowList);


#endif  // #ifdef omuPrimitiveCowList_h
