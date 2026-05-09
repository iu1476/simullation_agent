/* -*- mode: c++ -*- */

#ifndef SMAPltDataTypeEnm_h
#define SMAPltDataTypeEnm_h

/// Curve Data type definition
enum SMAPlt_DataTypeEnm
{
    SMAPlt_1D           = 0x00000000,    ///< 1D curve: ordinate per index
    SMAPlt_2D           = 0x00000001,    ///< 2D curve n (absc,ord) tuples
    SMAPlt_3D           = 0x00000002,    ///< 3D curve n (absc, ord, depth) tuples
    SMAPlt_Surface      = 0x00000004,    ///< mxn matrix 
    SMAPlt_3DGeneral    = 0x00000008,    ///< general surface,m absc, n(m) Ord
    SMAPlt_Linked       = 0x00000010,    ///< Linked value attached to each tuple
    SMAPlt_PerLinked    = 0x00000020,    ///< Curve/Surf per Linked value
    
    SMAPlt_Complex      = 0x00000100,    ///< Data is complex 
    SMAPlt_Vector       = 0x00000200,    ///< Data is vector

    SMAPlt_LOrdered     = 0x00001000,    ///< Linked value is ordered
    SMAPlt_LReal        = 0x00002000,    ///< Linked value is real
    SMAPlt_LInt         = 0x00004000     ///< Linked value is an integer
};


#endif  // #ifdef SMAPltDataTypeEnm_h


