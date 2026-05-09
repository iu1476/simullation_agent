/* -*- mode: c++ -*- */
#ifndef dgpKMeshElemLabelLeafIntObjh
#define dgpKMeshElemLabelLeafIntObjh

//
// Begin Local Includes
//
#include <dgbKLeafIntObj.h>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;
class dgpKMeshElemLabelLeaf;

//
// SECTION: Class definition
//

class dgpKMeshElemLabelLeafIntObj : public dgbKLeafIntObj
{
public:
	dgpKMeshElemLabelLeafIntObj(omuArguments& args);
	dgpKMeshElemLabelLeafIntObj(const dgpKMeshElemLabelLeafIntObj& copy);
	dgpKMeshElemLabelLeafIntObj(const dgpKMeshElemLabelLeaf*);
	~dgpKMeshElemLabelLeafIntObj();

	// Used for dynamic typing.
	static const char* TypeName();

	// needed to support cowList of omu primitive cows
	virtual omuPrimitive* Copy() const;

	omuPrimitive* Sequence();

private:

	// This is a pointer to the base class "baseLeaf" 
	dgpKMeshElemLabelLeaf* leaf;
};

#endif // #ifdef dgpKMeshElemLabelLeafIntObj_h