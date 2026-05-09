/* -*- mode: c++ -*- */
#ifndef itnKCouplingEditProc_h
#define itnKCouplingEditProc_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: itnKCouplingEditProc.h
//

// Includes

// Forward Declarations

class itnKDialogStep;
class modCYesNoStep;
class rgnKRegion;
class rgnKSelectRegionStep;
class modCStep;

// Begin local includes

#include <QString>
#include <itnKSubEditProcedure.h>
#include <omuVarrayPtr.h>
/*
#include <pslCsysPickStep.h>
*/
#include <rgnCTypes.h>

// Class definition

class itnKCouplingEditProc : public itnKSubEditProcedure
{
public:

	itnKCouplingEditProc(itnKProcedure* proc,
		const QString& couplingName);

	~itnKCouplingEditProc();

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

	// Method for generating temporary datum CSYS variables used in commands:
	QString DatumCommand();
	void HighlightDatumCsys(bool tf);

	QString GetCsysName(int instId, int featId) const;

	// Members

	rgnKRegion* region1; // 64, 8
	rgnKRegion* region2; // 72, 9

	omuVarrayPtr hits1; // 80
	omuVarrayPtr hits2; // 112

	QString formName; // 144, 18; 152, 19

	itnKDialogStep* editorStep; // 160, 20
	rgnKSelectRegionStep* region1Step; // 168, 21
	modCYesNoStep* regionOptionsStep; // 176, 22
	rgnKSelectRegionStep* region2Step; // 184, 23
	/*
	pslCsysPickStep *csysStep; // 192, 24
	*/
	QString region1Name; // 200, 25; 208, 26
	QString region1TmpCmd; // 216, 27; 224, 28
	QString region1Cmd; // 232, 29; 240, 30

	QString region2Name; // 248, 31; 256, 32
	QString region2TmpCmd; // 264, 33; 272, 34
	QString region2Cmd; // 280, 35; 288, 36

	bool region1Edited; // 296 flag for region being edited
	bool region2Edited; // 297 flag for region being edited

	bool csysEdited; // 298 flag for csys being edited
	QString csysName; // 304, 38; 312, 39 Name of the CSYS
	/*
	   pslCsysPickStep *csysValidStep; // 320, 40 Last valid pick step for csys
	*/
};

#endif