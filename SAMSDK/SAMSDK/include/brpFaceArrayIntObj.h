/* -*- mode: c++ -*- */
#ifndef brpFaceArrayIntObj_h
#define brpFaceArrayIntObj_h

//
// Begin Local Includes
//
#include <brpGeomSeqIntObj.h>

// End Local Includes

//
// Class definition
//

class brpFaceArrayIntObj : public brpGeomSeqIntObj
{
public:
    // Constructors, Destructor

    // array with only some of the elements valid
    brpFaceArrayIntObj(const ftrPrimaryObjShortcut& po, omuListArrayInt _subs);

    // array with only some of the elements valid and
    //     repr string if sequence is from mask
    brpFaceArrayIntObj(
        const ftrPrimaryObjShortcut& po,
        omuListArrayInt _subs,
        const QString& maskrepr,
        bool isfromMask
    );

    // array with only some of the elements valid and
    //     repr string if sequence is from coordinates
    brpFaceArrayIntObj(
        const ftrPrimaryObjShortcut& po,
        omuListArrayInt _subs,
        const QString& xyzArgs
    );

    // array containing all elements
    brpFaceArrayIntObj(
        const omuShortcut& bsc,
        const ftrPrimaryObjShortcut& po,
        int instId
    );

    ~brpFaceArrayIntObj() {}

    static const char* TypeName()
    {
        return "FaceArray";
    }

};

#endif  // #ifdef brpFaceArrayIntObj_h
