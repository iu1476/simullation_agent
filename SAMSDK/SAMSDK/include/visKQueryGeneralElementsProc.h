#ifndef visKQueryGeneralElementsProc_h_
#define visKQueryGeneralElementsProc_h_

// Begin Local Includes
#include <gdyCompositeHitSet.h>
#include <visKMeshPickProc.h>

// Forward Declarations
class edtKCommandObj;
class visKPickItemsStepOld;
class gdyCompositeHitSet;

class visKQueryGeneralElementsProc : public visKMeshPickProc
{
public:

	visKQueryGeneralElementsProc();
	~visKQueryGeneralElementsProc();

private:

	// Undefined copy and assignment
	visKQueryGeneralElementsProc(visKQueryGeneralElementsProc &);
	visKQueryGeneralElementsProc& operator=(visKQueryGeneralElementsProc &);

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
