/* -*- mode: c++ -*- */
#ifndef itnKConstraintCreateProc_h
#define itnKConstraintCreateProc_h

// Includes

// Forward Declarations

class modCStep;

// Begin local includes
#include <QString>
#include <itnKProcedure.h>

// Class definition

class itnKConstraintCreateProc : public itnKProcedure
{
public:

	itnKConstraintCreateProc();
	~itnKConstraintCreateProc();

protected:
	// Inherited virtual methods for mode management:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void BackupHook(const modCStep&);
	void ValueChangedHook(const modCStep&);

private:
	// Members:
	modCDialogStep* createStep; // 1872, 234 Create Constraint dialog step
	typTypeTag constrType;	// 1880, 470 interaction type
	QString constrName;	// 1888, 236; 1896, 237 interaction name
};

#endif // #ifdef itnKConstraintCreateProc_h