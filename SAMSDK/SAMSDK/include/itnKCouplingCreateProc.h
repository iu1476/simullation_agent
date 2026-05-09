/* -*- mode: c++ -*- */
#ifndef itnKCouplingCreateProc_h
#define itnKCouplingCreateProc_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: itnKCouplingCreateProc.h
//

// Includes

// Forward Declarations

class modCDialogStep;
class modCYesNoStep;
class rgnKSelectRegionStep;
class modCStep;

// Begin local includes

#include <QString>
#include <itnKSubCreateProcedure.h>
#include <omuVarrayPtr.h>
/*todo
#include <pslCsysPickStep.h>
*/
// Class definition

class itnKCouplingCreateProc : public itnKSubCreateProcedure
{
public:

	itnKCouplingCreateProc(
		itnKProcedure* proc,
		int seqNo,
		const QString& couplingName
	);

	~itnKCouplingCreateProc();

	void InstallHook();
	void StepTerminatedHook(int seqNo);
	void BackupHook(int);

	void HighlightRegions();
	void DehighlightRegions();

private:
	virtual void OptionDataHook(const modCStep&);

	void StartEditorDialogStep();
	void StartRegion1SelectionStep();
	void StartRegionOptionsSelectionStep();
	void StartRegion2SelectionStep();
	void StartCsysSelectionStep();

	QString DatumCommand();
	QString GetCsysName(int instId, int featId) const;

	// Members

	rgnKSelectRegionStep* region1Step; // 56, 7
	modCYesNoStep* regionOptionsStep; // 64, 8
	rgnKSelectRegionStep* region2Step; // 72, 9
	modCDialogStep* editorStep; // 80, 10
	/*
	pslCsysPickStep *csysStep; // 88, 11
	*/
	QString region1Name; // 96, 12; 104, 13
	QString region1TmpCmd; // 112, 14; 120, 15
	QString region1Cmd; // 128, 16; 136, 17

	QString region2Name; // 144, 18; 152, 19
	QString region2TmpCmd; // 160, 20; 168, 21
	QString region2Cmd; // 176, 22; 184, 23

	omuVarrayPtr hits1; // 192
	omuVarrayPtr hits2; // 224

	int regionSpace; // 256, 64

	bool csysEdited; // 260, flag for csys being edited
	QString csysName; // 264, 33; 272, 34 Name of the CSYS
	/*
	pslCsysPickStep *csysValidStep; // 280, 35 Last valid pick step for csys
	*/
};

#endif