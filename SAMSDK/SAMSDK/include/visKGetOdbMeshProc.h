#ifndef visKGetOdbMeshProc_h_
#define visKGetOdbMeshProc_h_

// Begin Local Includes
#include <gdyCompositeHitSet.h>
#include <visKMeshPickProc.h>
#include <modCYesNoStep.h>

#include <modCSubProcedure.h>
// Forward Declarations
class edtKCommandObj;
class modCDialogStep;
class gdyCompositeHitSet;

class visKGetOdbMeshProc : public modCSubProcedure
{
public:
	visKGetOdbMeshProc(
		modCSubProceduresHub* proc,
		int seqNo,
		const QString& fieldName
	);

	~visKGetOdbMeshProc();

private:

	// Undefined copy and assignment
	visKGetOdbMeshProc(visKGetOdbMeshProc &);
	visKGetOdbMeshProc& operator=(visKGetOdbMeshProc &);

	// Standard procedure hooks
	void InstallHook();
	void StepTerminatedHook(int seqNo);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep& step);
	void StepValueChanged(const modCStep&);


	// Data Members
	modCDialogStep  *OdbMeshStep;
};

#endif
#pragma once
