/* -*- mode: c++ -*- */


#ifndef dgpKSetsLeafIntObjh
#define dgpKSetsLeafIntObjh

//
// Begin Local Includes
//
#include <dgbKLeafIntObj.h>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;
class dgpKSetsLeaf;

//
// SECTION: Class definition
//

class dgpKSetsLeafIntObj : public dgbKLeafIntObj
{
public:
	dgpKSetsLeafIntObj(omuArguments& args);
	dgpKSetsLeafIntObj(const dgpKSetsLeafIntObj& copy);
	dgpKSetsLeafIntObj(const dgpKSetsLeaf*);
	~dgpKSetsLeafIntObj();

	// Used for dynamic typing.
	static const char* TypeName();

	// needed to support cowList of omu primitive cows
	virtual omuPrimitive* Copy() const;

	omuPrimitive* SetList();

private:

	// This is a pointer to the base class "baseLeaf" 
	dgpKSetsLeaf* leaf;
};

#endif // #ifdef dgpKSetsLeafIntObjh