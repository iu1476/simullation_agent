#ifndef _edtKMergeElementProc_H_
#define _edtKMergeElementProc_H_
//#include <edtKMeshEditProc.h>
#include <edtKModuleMeshEditProc.h>
#include <cowListInt.h>
#include <omiBlkBitVect.h>
#include <QVector>
#include <gdyCompositeHitSet.h>
// Forward Declarations

class edtKCommandObj;
class rgnKBasicSelectRgnStep;
class edtKDeleteElementOpts;
class edtKEditMeshBasicStep;

class pslBasicPickStep;
//
// Class definition
//

class edtKMergeElementProc : public edtKModuleMeshEditProc
{
public:
	// Constructors, Destructor
	edtKMergeElementProc();
	~edtKMergeElementProc();

protected:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep&);
	bool CheckClientData();

private:
	void SendCommand();
	void StartPickStep();
	void CreateMerge(const QString&, const QString&);



private:
	edtKCommandObj* _cmdObj; // 1912, 239
	rgnKBasicSelectRgnStep* selectStep;
	gdyCompositeHitSet pickedHitSet;
	pslPickStep* pickStep;
	modCDialogStep* _paramStep;

	pslBasicPickStep* _pickStep;
	
};
#endif
