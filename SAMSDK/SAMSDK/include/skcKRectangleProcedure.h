/* -*- mode: c++ -*- */
#ifndef skcKRectangleProcedure_h
#define skcKRectangleProcedure_h

//
// Begin Local Includes
//
#include <gslPoint.h>
#include <skcKBaseProcedure.h>

//
// Constants
//

//
// Forward declare 
//
class skcKPointStep;

//
// Class definition
//

class skcKRectangleProcedure : public skcKBaseProcedure
{
public:
	// Constructors, Destructor
	skcKRectangleProcedure();
	~skcKRectangleProcedure();

protected:
	//
	// Required virtuals from the base class.
	//
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);

private:

	void AddConstraints()const;
	//
	// Steps needed by procedure -- NOTE: following just example
	//
	skcKPointStep* s1; // 1880, 235
	skcKPointStep* s2; // 1888, 236

	//variables to be set in step 
	gslPoint point1; // 1896, 237 1st point 
	gslPoint point2; // 1936, 242 2nd point

};


#endif // #ifdef skcKRectangleProcedure_h