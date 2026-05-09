#ifndef edtKTranslateNodeProc_h_
#define edtKTranslateNodeProc_h_

// Begin Local Includes
#include <edtKModuleMeshEditProc.h>
#include <gdyCompositeHitSet.h>

// Forward Declarations
class SAMKCommandObj;
class rgnKSelectRegionStep;
class modCDialogStep;
class gdyCompositeHitSet;
class pslBasicPickStep;
class edtKTranslateNodeProc : public edtKModuleMeshEditProc
{
public:

	edtKTranslateNodeProc();
	~edtKTranslateNodeProc();

private:

	// Undefined copy and assignment
	edtKTranslateNodeProc(edtKTranslateNodeProc &);
	edtKTranslateNodeProc& operator=(edtKTranslateNodeProc &);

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
	rgnKSelectRegionStep *selectRgnStep;
	modCDialogStep  *ElementStep;
	SAMKCommandObj* cmdObj;

	pslBasicPickStep* _meshStep;

	QString modeType;
	QString distance;
	int numberOfTimes;
	bool deleteUnrefNodes;
};

#endif
