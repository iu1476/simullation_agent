#ifndef visKQueryGenerallP2PDistanceProc_h_
#define visKQueryGenerallP2PDistanceProc_h_

// Begin Local Includes
#include <gdyCompositeHitSet.h>
#include <visKMeshPickProc.h>

// Forward Declarations
class edtKCommandObj;
class visKPickItemsStepOld;
class gdyCompositeHitSet;

class visKQueryGenerallP2PDistanceProc : public visKMeshPickProc
{
public:

	visKQueryGenerallP2PDistanceProc();
	~visKQueryGenerallP2PDistanceProc();

private:

	// Undefined copy and assignment
	visKQueryGenerallP2PDistanceProc(visKQueryGenerallP2PDistanceProc &);
	visKQueryGenerallP2PDistanceProc& operator=(visKQueryGenerallP2PDistanceProc &);

	// Standard procedure hooks
	void InstallHook(const omuPrimitive *);
	void StepTerminatedHook(const modCStep &);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep& step);
	void StepValueChanged(const modCStep&);

	// Class methods
	void StartPickStep(int);
	void getNodeinfo(int);

	// Data Members
	visKPickItemsStepOld* visStepPick;
	float dx, dy, dz;
	int NodeNumber;

};

#endif
