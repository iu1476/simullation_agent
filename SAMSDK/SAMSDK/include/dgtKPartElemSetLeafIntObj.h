/* -*- mode: c++ -*- */

#ifndef dgtKPartElemSetLeafIntObj_h
#define dgtKPartElemSetLeafIntObj_h

//
// Begin Local Includes
//
#include <dgbKLeafIntObj.h>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;
class dgtKPartElemSetLeaf;

//
// SECTION: Class definition
//

class dgtKPartElemSetLeafIntObj : public dgbKLeafIntObj
{
public:
	dgtKPartElemSetLeafIntObj(omuArguments& args);
	dgtKPartElemSetLeafIntObj(const dgtKPartElemSetLeafIntObj& copy);
	dgtKPartElemSetLeafIntObj(const dgtKPartElemSetLeaf*);
	~dgtKPartElemSetLeafIntObj();

	// Used for dynamic typing.
	static const char* TypeName();

	// needed to support cowList of omu primitive cows
	virtual omuPrimitive* Copy() const;

	// Access
	dgtKPartElemSetLeaf* Leaf() const { return leaf; }

	//////////////////////////////////////////////////////////////
	// Member functions
	omuPrimitive* ElementSets();

private:
	// This is a pointer to the base class "baseLeaf" 
	dgtKPartElemSetLeaf* leaf;
};

#endif // #ifdef dgtKPartElemSetLeafIntObj_h