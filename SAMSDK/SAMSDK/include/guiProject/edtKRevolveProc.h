#ifndef edtKRevolveProc_h
#define edtKRevolveProc_h

#include <edtKModuleMeshEditProc.h>
#include <cowListInt.h>
#include <omiBlkBitVect.h>

class ftrPrimaryObject;
class ftrFeatureList;
class gdyEditor;
class bmgMeshEditor;
class edtKCommandObj;
class pslBasicPickStep;

//
// Class definition
//

class edtKRevolveProc : public edtKModuleMeshEditProc
{
public:
	// Constructors, Destructor
	edtKRevolveProc();
	~edtKRevolveProc();

	
protected:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep&);
	void StartSelectStep(int);
	
private:
	
	void GetFirstSelect();
	void SendCommand();
	void CreateRevolution(const QString&, const QString&, const QString&, const QString&);

private:
	ftrPrimaryObject* _primObj;
	ftrFeatureList* _flist;

	gdyEditor* _editor;
	bmgMeshEditor* _bmeEditor;

	modCDialogStep* _paramStep;
	edtKCommandObj* _cmdObj; // 1912, 239

	pslBasicPickStep* _meshStep;

	double modelAngel;
	int modelCircularNumber;
	bool merge;
	double tolerance;
	QString tmpObjStringFirst;
	QString elemSelStringFirst;

};


#endif