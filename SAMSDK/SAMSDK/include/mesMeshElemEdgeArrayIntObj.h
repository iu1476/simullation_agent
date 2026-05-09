/* -*- mode: c++ -*- */
#ifndef mesMeshElemEdgeArrayIntObj_h
#define mesMeshElemEdgeArrayIntObj_h

//
// Begin Local Includes
//
#include <mesSeqIntObj.h>

// End Local Includes

//
// Class definition
//

class mesMeshElemEdgeArrayIntObj : public mesSeqIntObj
{
public:
    // Constructors, Destructor

    // array with only some of the elements valid
    mesMeshElemEdgeArrayIntObj(
        const ftrPrimaryObjShortcut& po,
        omuListArrayInt _subs
    ) : mesSeqIntObj(po, BmeEdge, _subs)
    {
        DescribeType(TypeName());
    }

    // array containing all elements
    mesMeshElemEdgeArrayIntObj(
        const omuShortcut& bsc,
        const ftrPrimaryObjShortcut& po,
        uint instId
    ) : mesSeqIntObj(bsc, po, instId, BmeEdge)
    {
        DescribeType(TypeName());
    }

    ~mesMeshElemEdgeArrayIntObj() {}

    static const char* TypeName()
    {
        return "MeshElemEdgeArray";
    }

};

#endif  // #ifdef mesMeshElemEdgeArrayIntObj_h