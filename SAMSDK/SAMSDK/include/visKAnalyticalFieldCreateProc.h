/* -*- mode: c++ -*- */
#ifndef itnKConstraintCreateProc_h
#define itnKConstraintCreateProc_h

// Includes

// Forward Declarations

class modCStep;

// Begin local includes
#include <QString>
#include <modCSubProceduresHub.h>

// Class definition

class visKAnalyticalFieldCreateProc : public modCSubProceduresHub
{
public:

	visKAnalyticalFieldCreateProc();
	~visKAnalyticalFieldCreateProc();

protected:
	// Inherited virtual methods for mode management:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void BackupHook(const modCStep&);
	void ValueChangedHook(const modCStep&);

private:
	// Members:
	modCDialogStep* createStep; 
	QString fieldType;
	QString fieldName;	
};

#endif