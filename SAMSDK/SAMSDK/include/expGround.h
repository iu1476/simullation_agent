/* -*- mode: c++ -*- */
#ifndef expGround_h
#define expGround_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <expKnot.h>

//
// SECTION: Forward declarations
//

//
// SECTION: Class definition
//

class expGround : public expKnot
{
public:
	expGround();
	virtual ~expGround();

	// Needed for completeness when copying entire expression trees
	virtual expKnot* Copy() const;

	QString Print() const { return QString("  |\n  |\n exp_Ground -- NULL"); }

private:

};

#endif // #ifndef expGround_h