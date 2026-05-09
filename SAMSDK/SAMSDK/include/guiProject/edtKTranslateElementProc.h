#ifndef edtKTranslateElementProc_h_
#define edtKTranslateElementProc_h_

// Begin Local Includes
#include <edtKModuleMeshEditProc.h>
#include <gdyCompositeHitSet.h>

// Forward Declarations
class SAMKCommandObj;
class rgnKBasicSelectRgnStep;
class modCDialogStep;
class gdyCompositeHitSet;
class rgnKSelectRegionStep;
class edtKTranslateElementProc : public edtKModuleMeshEditProc
{
public:

	edtKTranslateElementProc();
	~edtKTranslateElementProc();

private:

	// Undefined copy and assignment
	edtKTranslateElementProc(edtKTranslateElementProc &);
	edtKTranslateElementProc& operator=(edtKTranslateElementProc &);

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
	QString distance;
	int numberOfTimes;
	bool deleteUnrefNodes;
	QString merge;
	double tol;


};

#endif
