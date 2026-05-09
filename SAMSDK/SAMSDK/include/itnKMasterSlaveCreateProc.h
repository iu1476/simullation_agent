/* -*- mode: c++ -*- */
#ifndef itnKMasterSlaveCreateProc_h
#define itnKMasterSlaveCreateProc_h

// Includes

// Forward Declarations

class modCDialogStep;
class modCYesNoStep;
class rgnKSelectRegionStep;

// Begin local includes

#include <QString> 
#include <itnKSubCreateProcedure.h>
#include <omuVarrayPtr.h>

// Class definition

class itnKMasterSlaveCreateProc : public itnKSubCreateProcedure
{
public:
	itnKMasterSlaveCreateProc(
		itnKProcedure* proc,
		int seqNo,
		const QString& objName,
		const QString& stpName,
		const QString& frmName
	);

	~itnKMasterSlaveCreateProc();

	virtual void InstallHook();
	virtual void StepTerminatedHook(int seqNo);
	virtual void ValueChangedHook(int seqNo);
	virtual void BackupHook(int);

	virtual void HighlightRegions();
	virtual void DehighlightRegions();

protected:
	virtual void StartRegion1SelectionStep();
	virtual void StartRegion2SelectionStep();
	rgnKSelectRegionStep* region1Step; // 56, 7
	rgnKSelectRegionStep* region2Step; // 64, 8

	modCYesNoStep* regionOptionsStep; // 72, 9
	QString regionOptionsStepName; // 80, 10; 88, 11

	virtual void StartEditorDialogStep();
	virtual void StartRegionOptionsSelectionStep();

	// Members

	QString formName; // 96, 12; 104, 13

	modCDialogStep* editorStep; // 112, 14

	QString region1Name; // 120, 15; 128, 16
	QString region1TmpCmd; // 136, 17; 144, 18
	QString region1Cmd; // 152, 19; 160, 20

	QString region2Name; // 168, 21; 176, 22
	QString region2TmpCmd; // 184, 23; 192, 24 
	QString region2Cmd; // 200, 25; 208, 26

	omuVarrayPtr hits1; // 216
	omuVarrayPtr hits2; // 248

	bool surfacesSwitched; // 280
};

#endif