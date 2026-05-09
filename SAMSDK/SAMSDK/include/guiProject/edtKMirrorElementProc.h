#ifndef edtKMirrorElementProc_h_
#define edtKMirrorElementProc_h_

// Begin Local Includes
#include <edtKModuleMeshEditProc.h>
#include <gdyCompositeHitSet.h>

// Forward Declarations
class SAMKCommandObj;
class rgnKBasicSelectRgnStep;
class modCDialogStep;
class gdyCompositeHitSet;
class rgnKSelectRegionStep;
class edtKMirrorElementProc : public edtKModuleMeshEditProc
{
public:

	edtKMirrorElementProc();
	~edtKMirrorElementProc();

private:

	// Undefined copy and assignment
	edtKMirrorElementProc(edtKMirrorElementProc &);
	edtKMirrorElementProc& operator=(edtKMirrorElementProc &);

	// Standard procedure hooks
	void InstallHook(const omuPrimitive *);
	void StepTerminatedHook(const modCStep &);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep& step);
	void StepValueChanged(const modCStep&);

	// Class methods
	void StartPickStep();
	void ShowDialog();
	void SendCommand();

	// Data Members
	rgnKBasicSelectRgnStep* selectStep;
	modCDialogStep  *ElementStep;
	SAMKCommandObj* cmdObj;

	rgnKSelectRegionStep* _meshStep;

	bool isCoordinatePlane;
	QString principalPlane;
	QString distance;
	omuPrimTuple x1y1z1;
	omuPrimTuple x2y2z2;
	omuPrimTuple x3y3z3;

	QString merge;
	double tol;


};

#endif
