/* -*- mode: c++ -*- */
#ifndef mesMeshNodeArrayIntObj_h
#define mesMeshNodeArrayIntObj_h

//
// Begin Local Includes
//
#include <mesSeqIntObj.h>

// End Local Includes

//
// Class definition
//

class mesMeshNodeArrayIntObj : public mesSeqIntObj
{
public:
    // Constructors, Destructor

    // array with only some of the elements valid
    mesMeshNodeArrayIntObj(
        const ftrPrimaryObjShortcut& po,
        omuListArrayInt _subs
    ) : mesSeqIntObj(po, BmeNode, _subs)
    {
        DescribeType(TypeName());
    }

    // array containing all elements
    mesMeshNodeArrayIntObj(
        const omuShortcut& bsc,
        const ftrPrimaryObjShortcut& po,
        uint instId
    ) : mesSeqIntObj(bsc, po, instId, BmeNode)
    {
        DescribeType(TypeName());
    }

    ~mesMeshNodeArrayIntObj() {}

    static const char* TypeName()
    {
        return "MeshNodeArray";
    }

};

#endif  // #ifdef mesMeshNodeArrayIntObj_h
