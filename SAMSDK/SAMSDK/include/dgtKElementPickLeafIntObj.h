/* -*- mode: c++ -*- */

#ifndef dgtKElementPickLeafIntObj_h
#define dgtKElementPickLeafIntObj_h

//
// Begin Local Includes
//
#include <dgbKLeafIntObj.h>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;
class dgtKElementPickLeaf;

//
// SECTION: Class definition
//

class dgtKElementPickLeafIntObj : public dgbKLeafIntObj
{
public:
	dgtKElementPickLeafIntObj(omuArguments& args);
	dgtKElementPickLeafIntObj(const dgtKElementPickLeafIntObj& copy);
	dgtKElementPickLeafIntObj(const dgtKElementPickLeaf*);
	~dgtKElementPickLeafIntObj();

	// Used for dynamic typing.
	static const char* TypeName();

	// needed to support cow_List of omu primitive cows
	virtual omuPrimitive* Copy() const;

	// Access
	dgtKElementPickLeaf* Leaf() const { return leaf; }

	//////////////////////////////////////////////////////////////
	// Member functions
	omuPrimitive* Elements();

private:
	// This is a pointer to the base class "baseLeaf" 
	dgtKElementPickLeaf* leaf;
};

#endif // #ifdef dgtKElementPickLeafIntObj_h