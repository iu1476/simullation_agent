/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: brpVertexArrayIntObj
// 
// Description:
//    Defines an Interface Object that supports sketch.geom[4]
//


#ifndef brpVertexArrayIntObj_h
#define brpVertexArrayIntObj_h

//
// Begin Local Includes
//
#include <brpGeomSeqIntObj.h>

// End Local Includes

//
// Class definition
//

class brpVertexArrayIntObj : public brpGeomSeqIntObj
{
  public:
    // Constructors, Destructor

    // array with only some of the elements valid
    brpVertexArrayIntObj(
		const ftrPrimaryObjShortcut& po,
		omuListArrayInt _subs,
		bool isIgnored = false
	);

    // array with only some of the elements valid and
    //     repr string if sequence is from mask
    brpVertexArrayIntObj(
		const ftrPrimaryObjShortcut& po,
		omuListArrayInt _subs,
		const QString& maskrepr,
		bool isfromMask,
		bool isIgnored = false
	) ;
    
    // array with only some of the elements valid and
    //     repr string if sequence is from coordinates
    brpVertexArrayIntObj(
		const ftrPrimaryObjShortcut& po,
		const QString& xyzArgs,
		omuListArrayInt _subs,
		bool isIgnored = false
	);

    // array containing all elements
    brpVertexArrayIntObj(
		const omuShortcut &bsc,
		const ftrPrimaryObjShortcut& po,
		int instId,
		bool isIgnored = false
	) ;

    ~brpVertexArrayIntObj() {}

    static const char *TypeName()
      { return "VertexArray"; }

};

#endif  // #ifdef brpVertexArrayIntObj_h
