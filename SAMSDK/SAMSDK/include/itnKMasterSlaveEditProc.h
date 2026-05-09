/* -*- mode: c++ -*- */
#ifndef itnKMasterSlaveEditProc_h
#define itnKMasterSlaveEditProc_h

// Includes

// Forward Declarations

class itnKDialogStep;
class modCYesNoStep;
class rgnKRegion;
class rgnKSelectRegionStep;

// Begin local includes

#include <QString>
#include <itnKSubEditProcedure.h>
#include <omuVarrayPtr.h>
#include <rgnCTypes.h>

// Class definition

class itnKMasterSlaveEditProc : public itnKSubEditProcedure
{
public:

	itnKMasterSlaveEditProc(
		itnKProcedure* proc,
		const QString& objName,
		const QString& stpName,
		const QString& frmName
	);

	~itnKMasterSlaveEditProc();

	virtual void InstallHook();
	virtual void StepTerminatedHook(int seqNo);
	virtual void ValueChangedHook(int seqNo);
	virtual void BackupHook(int);

	virtual void HighlightRegions();
	virtual void DehighlightRegions();

protected:

	rgnKRegion* region1; // 64, 8
	rgnKRegion* region2; // 72, 9

	omuVarrayPtr hits1; // 80
	omuVarrayPtr hits2; // 112

protected:
	virtual void StartRegion1SelectionStep();
	virtual void StartRegion2SelectionStep();
	rgnKSelectRegionStep* region1Step;  // 144, 18
	rgnKSelectRegionStep* region2Step; // 152, 19

	modCYesNoStep* regionOptionsStep; // 160, 20
	QString regionOptionsStepName; // 168, 21; 176, 22

	virtual void StartEditorDialogStep();
	virtual void StartRegionOptionsSelectionStep();

	virtual void HighlightRegion1(bool tf);
	virtual void HighlightRegion2(bool tf);

	// Members

	QString formName; // 184, 23; 192, 24

	itnKDialogStep* editorStep; // 200, 25

	QString region1Name; // 208, 26; 216, 27
	QString region1TmpCmd; // 224, 28; 232, 29
	QString region1Cmd; // 240, 30; 248, 31

	QString region2Name; // 256, 32; 264, 33
	QString region2TmpCmd; // 272, 34; 280, 35
	QString region2Cmd; // 288, 36; 296, 37

	bool region1Edited; // 304 flag for region being edited
	bool region2Edited; // 305 flag for region being edited

	bool surfacesSwitched; // 306

	bool region2IsSurf; // 307
};

#endif