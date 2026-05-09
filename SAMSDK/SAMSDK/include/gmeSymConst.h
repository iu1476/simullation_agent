/* -*- mode: c++ -*- */
#ifndef gmeSymConst_h
#define gmeSymConst_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//


#include <omuPrimEnum.h>

enum gmeElementTypeValues {
    LINE2 = 0,
    LINE3,
    TRI3,
	QUAD4,
    TRI6,
    QUAD8,
    TET4,
    TET10,
    WEDGE6,
    WEDGE15,
    HEX8,
    HEX20,
    PYR5
};

typedef omuPrimEnum<gmeElementTypeValues, 1> gmeElementTypeConst;

#define gmeMaxSize 1e15

#endif  // #ifdef gmeSymConst_h