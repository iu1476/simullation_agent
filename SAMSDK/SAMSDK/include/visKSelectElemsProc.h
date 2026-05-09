#ifndef visKSelectElemsProc_h_
#define visKSelectElemsProc_h_

// Begin Local Includes
#include <gdyCompositeHitSet.h>
#include <visKMeshPickProc.h>
#include <modCYesNoStep.h>

// Forward Declarations
class edtKCommandObj;
class visKPickItemsStepOld;
class gdyCompositeHitSet;

class visKSelectElemsProc : public visKMeshPickProc
{
public:

	visKSelectElemsProc();
	~visKSelectElemsProc();

private:

	// Undefined copy and assignment
	visKSelectElemsProc(visKSelectElemsProc &);
	visKSelectElemsProc& operator=(visKSelectElemsProc &);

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
