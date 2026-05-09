/* -*- mode: c++ -*- */
#ifndef brpEdgeArrayIntObj_h
#define brpEdgeArrayIntObj_h

//
// Begin Local Includes
//
#include <brpGeomSeqIntObj.h>

// End Local Includes

//
// Class definition
//

class brpEdgeArrayIntObj : public brpGeomSeqIntObj
{
public:
	// Constructors, Destructor

	// array with only some of the elements valid
	brpEdgeArrayIntObj(
		const ftrPrimaryObjShortcut& po,
		omuListArrayInt _subs,
		bool isIgnored = false
	);

	// array with only some of the elements valid and
	//     repr string if sequence is from mask
	brpEdgeArrayIntObj(
		const ftrPrimaryObjShortcut& po,
		omuListArrayInt _subs,
		const QString& maskrepr,
		bool isfromMask,
		bool isIgnored = false
	);

	// array with only some of the elements valid and
	//     repr string if sequence is from coordinates
	brpEdgeArrayIntObj(
		const ftrPrimaryObjShortcut& po,
		const QString& xyzArgs,
		omuListArrayInt _subs,
		bool isIgnored = false
	);

	// array containing all elements
	brpEdgeArrayIntObj(
		const omuShortcut& bsc,
		const ftrPrimaryObjShortcut& po,
		int instId,
		bool isIgnored = false
	);

	~brpEdgeArrayIntObj() {}

	static const char* TypeName()
	{
		return "EdgeArray";
	}

};

#endif  // #ifdef brpEdgeArrayIntObj_h
