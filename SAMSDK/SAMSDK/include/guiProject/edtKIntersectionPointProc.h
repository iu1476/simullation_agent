#ifndef _edtKIntersectionPointProc_H_
#define _edtKIntersectionPointProc_H_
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

class edtKIntersectionPointProc : public edtKModuleMeshEditProc
{
public:
	// Constructors, Destructor
	edtKIntersectionPointProc();
	~edtKIntersectionPointProc();

protected:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep&);
	

private:

	QString tmpObjString_first;
	QString elemSelString_first;
	QString tmpObjString_second;
	QString elemSelString_second;

private:
	void GetRegion();
	void CreateNode(const QString&, const QString&);
	void StartSelectStep();
	

	
	ftrPrimaryObject* _primObj;
	modCDialogStep* _paramStep;
	edtKCommandObj* _cmdObj; // 1912, 239

	pslBasicPickStep* _meshStep;


	QString tmpCmdString;
	QString cmdString;
};
#endif
