/* -*- mode: c++ -*- */

#ifndef dgpKMeshNodeLabelLeafIntObjh
#define dgpKMeshNodeLabelLeafIntObjh

//
// Begin Local Includes
//
#include <dgbKLeafIntObj.h>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;
class dgpKMeshNodeLabelLeaf;

//
// SECTION: Class definition
//

class dgpKMeshNodeLabelLeafIntObj : public dgbKLeafIntObj
{
public:
	dgpKMeshNodeLabelLeafIntObj(omuArguments& args);
	dgpKMeshNodeLabelLeafIntObj(const dgpKMeshNodeLabelLeafIntObj& copy);
	dgpKMeshNodeLabelLeafIntObj(const dgpKMeshNodeLabelLeaf*);
	~dgpKMeshNodeLabelLeafIntObj();

	// Used for dynamic typing.
	static const char* TypeName();

	// needed to support cowList of omu primitive cows
	virtual omuPrimitive* Copy() const;

	omuPrimitive* Sequence();

private:

	// This is a pointer to the base class "baseLeaf" 
	dgpKMeshNodeLabelLeaf* leaf;
};

#endif // #ifdef dgpKMeshNodeLabelLeafIntObj_h