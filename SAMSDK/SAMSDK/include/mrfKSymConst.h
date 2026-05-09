/* -*- mode: c++ -*- */
#ifndef mrfKSymConst_h
#define mrfKSymConst_h

// Begin Local Includes
#include <omuPrimEnum.h>


// This is used for orphan part mesh refining.
enum mrfKElemShapeEnm
{
    mrfK_TriShape = 0,
    mrfK_QuadShape,
    mrfK_QuadDomShape,
    mrfK_TetShape
};

typedef omuPrimEnum<mrfKElemShapeEnm,1>  mrfKElemShapeConst;


#endif  // #ifdef mrfKSymConst_h
