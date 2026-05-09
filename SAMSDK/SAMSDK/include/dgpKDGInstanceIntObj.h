/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: dgpKDGInstanceIntObj.h
// 
// Description:
//


#ifndef dgpKDGInstanceIntObj_h
#define dgpKDGInstanceIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <QString>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class dgpKDisplayGroupInstance;
class dgbKDisplayGroupInstanceCat;

//
// SECTION: Class definition
//

class dgpKDGInstanceIntObj : public omuInterfaceObj
{
public:
	dgpKDGInstanceIntObj(const omuShortcut&,
		dgbKDisplayGroupInstanceCat* cat,
		uint id);
	~dgpKDGInstanceIntObj();

	// Used for dynamic typing.
	static const char* TypeName();

	// needed to support cow_List of omu primitive cows
	virtual omuPrimitive* Copy() const;

	// Members
	omuPrimitive* GetName();

private:
	uint dgInstId; // 584, 146
	dgbKDisplayGroupInstanceCat* dgInstCat; // 592, 74

	dgpKDGInstanceIntObj(const dgpKDGInstanceIntObj&);
};

#endif // #ifdef dgpKDGInstanceIntObj_h