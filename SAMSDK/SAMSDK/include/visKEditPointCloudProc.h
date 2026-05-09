#ifndef visKEditPointCloudProc_h_
#define visKEditPointCloudProc_h_

// Begin Local Includes
#include <gdyCompositeHitSet.h>
#include <visKMeshPickProc.h>
#include <modCYesNoStep.h>
#include <modCSubProcedure.h>

// Forward Declarations
class edtKCommandObj;
class modCDialogStep;
class gdyCompositeHitSet;


class visKEditPointCloudProc : public modCSubProcedure
{
public:

	visKEditPointCloudProc(
		modCSubProceduresHub* proc,
		const QString& fieldName
	);
	~visKEditPointCloudProc();

private:

	// Undefined copy and assignment
	visKEditPointCloudProc(visKEditPointCloudProc &);
	visKEditPointCloudProc& operator=(visKEditPointCloudProc &);

	// Standard procedure hooks
	void InstallHook();
	void StepTerminatedHook(int seqNo);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep& step);
	void StepValueChanged(const modCStep&);


	// Data Members
	modCDialogStep  *pointCloudStep;
	QString m_fieldName;
};

#endif
#pragma once
