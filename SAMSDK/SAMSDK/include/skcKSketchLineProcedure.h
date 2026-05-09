/* -*- mode: c++ -*- */
#ifndef skcKSketchLineProcedure_h
#define skcKSketchLineProcedure_h

//
// Begin Local Includes
//
#include <gslPoint.h>
#include <skcKBaseProcedure.h>
#include <skcKSketchModeTypes.h>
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

class skcKSketchLineProcedure : public skcKBaseProcedure
{
public:
	// Constructors, Destructor

	skcKSketchLineProcedure(bool construction = false);
	~skcKSketchLineProcedure();

protected:
	//
	// Required virtuals from the base class.
	//
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void StepAbortHook(const modCStep&);
	void BackupHook(const modCStep& CurrentStep);

private:

	void AddConstraints();
	void AddCoincident();
	SketchModeType mode; // 1880, 470
	skcKPointStep* s1; // 1888, 236
	skcKPointStep* s2; // 1896, 237

	// variables to be set in step for start and end point
	gslPoint point1; // 1904, 238 1st point 
	gslPoint point2; // 1944, 243 2nd point
	int point1GeomId; // 1984, 496
	gslPoint startPoint; // 1992, 249 original start point

	bool checkCoincidenceForS1; // 2032
};


#endif // #ifdef skcKSketchLineProcedure_h