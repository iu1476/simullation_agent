/* -*- mode: c++ -*- */
#ifndef itnKDAATiedSurfacesCreateProc_h
#define itnKDAATiedSurfacesCreateProc_h

// Includes

// Forward Declarations
class modCYesNoStep;

// Begin local includes
#include <itnKMasterSlaveCreateProc.h>

// Class definition
class itnKDAATiedSurfacesCreateProc : public itnKMasterSlaveCreateProc
{
public:

	itnKDAATiedSurfacesCreateProc(itnKProcedure* proc,
		int seqNo,
		const QString& tieName);

	~itnKDAATiedSurfacesCreateProc();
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