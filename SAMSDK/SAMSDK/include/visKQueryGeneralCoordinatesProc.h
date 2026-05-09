#ifndef visKQueryGeneralCoordinatesProc_h_
#define visKQueryGeneralCoordinatesProc_h_

// Begin Local Includes
#include <gdyCompositeHitSet.h>
#include <visKMeshPickProc.h>
#include <modCYesNoStep.h>

// Forward Declarations
class edtKCommandObj;
class visKPickItemsStepOld;
class gdyCompositeHitSet;

class visKQueryGeneralCoordinatesProc : public visKMeshPickProc
{
public:

	visKQueryGeneralCoordinatesProc();
	~visKQueryGeneralCoordinatesProc();

private:

	// Undefined copy and assignment
	visKQueryGeneralCoordinatesProc(visKQueryGeneralCoordinatesProc &);
	visKQueryGeneralCoordinatesProc& operator=(visKQueryGeneralCoordinatesProc &);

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
