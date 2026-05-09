/* -*- mode: c++ -*- */

#ifndef asoKInstanceLeafIntObj_h
#define asoKInstanceLeafIntObj_h

//
// Begin Local Includes
//
#include <dgbKLeafIntObj.h>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;
class asoKInstanceLeaf;

//
// SECTION: Class definition
//

class asoKInstanceLeafIntObj : public dgbKLeafIntObj
{
public:
	asoKInstanceLeafIntObj(omuArguments& args);
	asoKInstanceLeafIntObj(const asoKInstanceLeafIntObj& copy);
	asoKInstanceLeafIntObj(const asoKInstanceLeaf*);
	~asoKInstanceLeafIntObj();

	// Used for dynamic typing.
	static const char* TypeName();

	// needed to support cowList of omu primitive cows
	virtual omuPrimitive* Copy() const;

	omuPrimitive* Instances();

private:

	// This is a pointer to the base class "baseLeaf" 
	asoKInstanceLeaf* leaf;
};

#endif // #ifdef asoKInstanceLeafIntObj_h