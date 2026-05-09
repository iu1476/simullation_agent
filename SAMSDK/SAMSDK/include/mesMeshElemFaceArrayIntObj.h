/* -*- mode: c++ -*- */
#ifndef mesMeshElemFaceArrayIntObj_h
#define mesMeshElemFaceArrayIntObj_h

//
// Begin Local Includes
//
#include <mesSeqIntObj.h>

// End Local Includes

//
// Class definition
//

class mesMeshElemFaceArrayIntObj : public mesSeqIntObj
{
public:
    // Constructors, Destructor

    // array with only some of the elements valid
    mesMeshElemFaceArrayIntObj(
        const ftrPrimaryObjShortcut& po,
        omuListArrayInt _subs
    ) : mesSeqIntObj(po, BmeFace, _subs)
    {
        DescribeType(TypeName());
    }

    // array containing all elements
    mesMeshElemFaceArrayIntObj(
        const omuShortcut& bsc,
        const ftrPrimaryObjShortcut& po,
        uint instId
    ) : mesSeqIntObj(bsc, po, instId, BmeFace)
    {
        DescribeType(TypeName());
    }

    ~mesMeshElemFaceArrayIntObj() {}

    static const char* TypeName()
    {
        return "MeshElemFaceArray";
    }

};

#endif  // #ifdef mesMeshElemFaceArrayIntObj_h