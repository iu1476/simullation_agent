/* -*- mode: c++ -*- */
#ifndef mesMeshElementArrayIntObj_h
#define mesMeshElementArrayIntObj_h

//
// Begin Local Includes
//
#include <mesSeqIntObj.h>

// End Local Includes

//
// Class definition
//

class mesMeshElementArrayIntObj : public mesSeqIntObj
{
public:
    // Constructors, Destructor

    // array with only some of the elements valid
    mesMeshElementArrayIntObj(
        const ftrPrimaryObjShortcut& po,
        omuListArrayInt _subs) 
        : mesSeqIntObj(po, BmeElement, _subs)
    {
        DescribeType(TypeName());
    }

    // array containing all elements
    mesMeshElementArrayIntObj(
        const omuShortcut& bsc,
        const ftrPrimaryObjShortcut& po,
        uint instId) 
        : mesSeqIntObj(bsc, po, instId, BmeElement)
    {
        DescribeType(TypeName());
    }

    ~mesMeshElementArrayIntObj() {}

    static const char* TypeName()
    {
        return "MeshElementArray";
    }
};

#endif  // #ifdef mesMeshElementArrayIntObj_h
