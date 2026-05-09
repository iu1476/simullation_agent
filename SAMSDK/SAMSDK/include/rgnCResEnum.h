#ifndef rgnCResEnum_h
#define rgnCResEnum_h

// Begin local includes
#include <omuPrimEnum.h>

enum resSetTypeEnm {
     res_SETTYPE_NODE,
     res_SETTYPE_ELEMENT,
     res_SETTYPE_SURFACE,
     res_SETTYPE_SURFACE_ELEMENT,
     res_SETTYPE_SURFACE_FACET,
     res_SETTYPE_SURFACE_EDGE,
     res_SETTYPE_SURFACE_NODE,
     res_dummy, // feel free to use for something. Needed a blank space
                // to correct an issue with a misplaced enum 
     res_SETTYPE_SURFACE_ANALYTICAL,
     res_NUM_SET_TYPE // Counter. Add all new types before
};

typedef omuPrimEnum<resSetTypeEnm,1> resSetTypeEnmPE;

#endif

