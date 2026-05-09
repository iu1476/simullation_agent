#ifndef visKEditOdbMeshProc_h_
#define visKEditOdbMeshProc_h_

// Begin Local Includes
#include <gdyCompositeHitSet.h>
#include <visKMeshPickProc.h>
#include <modCYesNoStep.h>
#include <modCSubProcedure.h>

// Forward Declarations
class edtKCommandObj;
class modCDialogStep;
class gdyCompositeHitSet;


class visKEditOdbMeshProc : public modCSubProcedure
{
public:

	visKEditOdbMeshProc(
		modCSubProceduresHub* proc,
		const QString& fieldName
	);
	~visKEditOdbMeshProc();

private:

	// Undefined copy and assignment
	visKEditOdbMeshProc(visKEditOdbMeshProc &);
	visKEditOdbMeshProc& operator=(visKEditOdbMeshProc &);

	// Standard procedure hooks
	void InstallHook();
	void StepTerminatedHook(int seqNo);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep& step);
	void StepValueChanged(const modCStep&);


	// Data Members
	modCDialogStep  *OdbMeshStep;
	QString m_fieldName;
};

#endif
#pragma once
