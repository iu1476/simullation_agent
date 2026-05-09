/* -*- mode: c++ -*- */
#ifndef dgbKDisplayGrpCreateProc_h
#define dgbKDisplayGrpCreateProc_h

//
// Begin Local Includes
//
#include <modCProcedure.h>

//
// Class definition
//

class dgbKDisplayGrpCreateProc : public modCProcedure
{
public:

	dgbKDisplayGrpCreateProc();
	~dgbKDisplayGrpCreateProc();

protected:

	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void CancelHook(const modCStep&);
	void ValueChangedHook(const modCStep&);

private:

	void CleanUpSteps();
};

#endif // #ifdef dgbKDisplayGrpCreateProc_h