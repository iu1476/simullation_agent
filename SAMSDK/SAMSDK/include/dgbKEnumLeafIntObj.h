/* -*- mode: c++ -*- */

#ifndef dgbKEnumLeafIntObj_h
#define dgbKEnumLeafIntObj_h

// Begin Local Includes
#include <dgbKLeafIntObj.h>

// SECTION: Forward Declarations
class omuPrimitive;
class omuArguments;
class dgbKEnumLeaf;

// SECTION: Class definition

class dgbKEnumLeafIntObj : public dgbKLeafIntObj
{
public:
	dgbKEnumLeafIntObj(omuArguments& args);
	dgbKEnumLeafIntObj(const dgbKEnumLeafIntObj& copy);
	dgbKEnumLeafIntObj(const dgbKEnumLeaf*);
	~dgbKEnumLeafIntObj();

	// Used for dynamic typing.
	static const char* TypeName();

	// needed to support cow_List of omu primitive cows
	virtual omuPrimitive* Copy() const;

	const dgbKEnumLeaf* Leaf() { return leaf; }

	//////////////////////////////////////////////////////////////
	// Method functions

	//////////////////////////////////////////////////////////////
	// Member functions
	omuPrimitive* Value();

private:
	// This is a pointer to the base class "baseLeaf" 
	dgbKEnumLeaf* leaf; // 592, 74
};

#endif // #ifdef dgbKEnumLeafIntObj_h