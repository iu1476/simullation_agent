/* -*- mode: c++ -*- */
#ifndef itnKTiedSurfacesCreateProc_h
#define itnKTiedSurfacesCreateProc_h

// Includes

// Forward Declarations
class modCYesNoStep;

// Begin local includes
#include <itnKMasterSlaveCreateProc.h>

// Class definition
class itnKTiedSurfacesCreateProc : public itnKMasterSlaveCreateProc
{
public:

	itnKTiedSurfacesCreateProc(itnKProcedure* proc,
		int seqNo,
		const QString& tieName);

	~itnKTiedSurfacesCreateProc();
	virtual void InstallHook();
	virtual void StepTerminatedHook(int seqNo);

protected:

	virtual void StartRegion1SelectionStep();
	virtual void StartRegion2SelectionStep();
	virtual void StartEditorDialogStep();

	void StartMstrRegionOptionStep();
	modCYesNoStep* mstrRegionOptionsStep; // 288, 36
};

#endif