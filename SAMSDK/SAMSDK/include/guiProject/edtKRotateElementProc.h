#ifndef edtKRotateElementProc_h_
#define edtKRotateElementProc_h_

// Begin Local Includes
#include <edtKModuleMeshEditProc.h>
#include <gdyCompositeHitSet.h>

// Forward Declarations
class SAMKCommandObj;
class rgnKBasicSelectRgnStep;
class modCDialogStep;
class gdyCompositeHitSet;
class rgnKSelectRegionStep;
class edtKRotateElementProc : public edtKModuleMeshEditProc
{
public:

	edtKRotateElementProc();
	~edtKRotateElementProc();

private:

	// Undefined copy and assignment
	edtKRotateElementProc(edtKRotateElementProc &);
	edtKRotateElementProc& operator=(edtKRotateElementProc &);

	// Standard procedure hooks
	void InstallHook(const omuPrimitive *);
	void StepTerminatedHook(const modCStep &);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep& step);
	void StepValueChanged(const modCStep&);
	bool CheckClientData();

	// Class methods
	void StartPickStep();
	void ShowDialog();
	void SendCommand();

	// Data Members
	rgnKBasicSelectRgnStep* selectStep;
	modCDialogStep  *ElementStep;
	SAMKCommandObj* cmdObj;

	rgnKSelectRegionStep* _meshStep;

	QString modeType;
	//QString distance;
	QString axis;
	double angle;
	int numberOfTimes;
	bool deleteUnrefNodes;
	QString merge;
	double tol;


};

#endif
