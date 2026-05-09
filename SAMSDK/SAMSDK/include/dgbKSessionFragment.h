/* -*- mode: c++ -*- */
#ifndef dgbKSessionFragment_h
#define dgbKSessionFragment_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//

#include <sesKSessionFragment.h>

//
// SECTION: Forward Declarations
//

//
// SECTION: Class definition
//

class dgbKSessionFragment : public sesKSessionFragment
{
public:
	dgbKSessionFragment();
	~dgbKSessionFragment();

	omuPrimitive* Copy() const;

	//
	// Display Group methods
	//
	omuPrimitive* DisplayGroup(omuArguments&);

	//
	// Members
	//
	omuPrimitive* GetDisplayGroupDict();
	omuPrimitive* GetPrtDisplayGroupDict();
	omuPrimitive* GetAssyDisplayGroupDict();
	omuPrimitive* GetOdbDisplayGroupDict();
	omuPrimitive* GetPickingExpression();

	// inheritted method to modify command path to trigger query
	virtual QString CommandPath(const QString&, const QString&, omuArguments&) const;

private:

};


#endif // #ifdef dgbKSessionFragment_h