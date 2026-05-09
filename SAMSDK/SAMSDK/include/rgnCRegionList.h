/* -*- mode: c++ -*- */
#ifndef rgnCRegionList_h
#define rgnCRegionList_h
//
// Includes
//

// Begin local includes

#include <clsxoList.h>
#include <rgnCRegion.h>
#include <mdlPropagatingAttribute.h>

//
// Template declarations
//

CLSxoLIST_ITER_DECL(rgnCRegion, rgnCRegionList);
MDLPROP_ATTR_DECL(rgnCRegionList, rgnCPropRegionList);

enum rgnCRegionType { rgnC_INTERNAL, rgnC_EXTERNAL, rgnC_ALLTYPES };


#endif  // #ifdef rgnC_RegionList_h
