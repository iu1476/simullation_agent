#ifndef visKSelectNodesProc_h_
#define visKSelectNodesProc_h_

// Begin Local Includes
#include <gdyCompositeHitSet.h>
#include <visKMeshPickProc.h>
#include <modCYesNoStep.h>

// Forward Declarations
class edtKCommandObj;
class visKPickItemsStepOld;
class gdyCompositeHitSet;

class visKSelectNodesProc : public visKMeshPickProc
{
public:

	visKSelectNodesProc();
	~visKSelectNodesProc();

private:

	// Undefined copy and assignment
	visKSelectNodesProc(visKSelectNodesProc &);
	visKSelectNodesProc& operator=(visKSelectNodesProc &);

	// Standard procedure hooks
	void InstallHook(const omuPrimitive *);
	void StepTerminatedHook(const modCStep &);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep& step);
	void StepValueChanged(const modCStep&);

	// Class methods
	void StartPickStep();
	void SendCommand();

	// Data Members
	visKPickItemsStepOld* visStepPick;
};

#endif
