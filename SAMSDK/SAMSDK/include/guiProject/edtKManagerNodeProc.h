#ifndef edtKManagerNodeProc_h_
#define edtKManagerNodeProc_h_

// Begin Local Includes
#include <edtKMeshEditProc.h>
#include <gdyCompositeHitSet.h>

// Forward Declarations
class SAMKCommandObj;
class rgnKSelectRegionStep;
class modCDialogStep;
class gdyCompositeHitSet;

class edtKManagerNodeProc : public edtKMeshEditProc
{
public:

	edtKManagerNodeProc();
	~edtKManagerNodeProc();

private:

	// Undefined copy and assignment
	edtKManagerNodeProc(edtKManagerNodeProc &);
	edtKManagerNodeProc& operator=(edtKManagerNodeProc &);

	// Standard procedure hooks
	void InstallHook(const omuPrimitive *);
	void StepTerminatedHook(const modCStep &);
	void ValueChangedHook(const modCStep&);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep& step);
	bool CheckClientData();
	// Class methods
	void ShowDialog();
	void SendCommand();

	// Data Members
	modCDialogStep  *ManagerNodesStep;
	SAMKCommandObj* cmdObj;


};

#endif
