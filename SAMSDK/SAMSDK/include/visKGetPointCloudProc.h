#ifndef visKGetPointCloudProc_h_
#define visKGetPointCloudProc_h_

// Begin Local Includes
#include <gdyCompositeHitSet.h>
#include <visKMeshPickProc.h>
#include <modCYesNoStep.h>

#include <modCSubProcedure.h>
// Forward Declarations
class edtKCommandObj;
class modCDialogStep;
class gdyCompositeHitSet;

class visKGetPointCloudProc : public modCSubProcedure
{
public:
	visKGetPointCloudProc(
		modCSubProceduresHub* proc,
		int seqNo,
		const QString& fieldName
	);

	~visKGetPointCloudProc();

private:

	// Undefined copy and assignment
	visKGetPointCloudProc(visKGetPointCloudProc &);
	visKGetPointCloudProc& operator=(visKGetPointCloudProc &);

	// Standard procedure hooks
	void InstallHook();
	void StepTerminatedHook(int seqNo);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep& step);
	void StepValueChanged(const modCStep&);


	// Data Members
	modCDialogStep  *pointCloudStep;
};

#endif
#pragma once
