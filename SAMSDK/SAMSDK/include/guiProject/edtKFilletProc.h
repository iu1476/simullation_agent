#ifndef edtKFilletProc_h
#define edtKFilletProc_h

//#include <modCPickProcedure.h>
#include <edtKModuleMeshEditProc.h>
#include <cowListInt.h>
#include <omiBlkBitVect.h>
class ftrPrimaryObject;
class ftrFeatureList;
class gdyEditor;
class bmgMeshEditor;
class edtKCommandObj;
class pslBasicPickStep;
class modCYesNoStep;
class modCErrorStep;
class modCWarningStep;

//
// Class definition
//

class edtKFilletProc : public edtKModuleMeshEditProc
{
public:
	// Constructors, Destructor
	edtKFilletProc();
	~edtKFilletProc();

	double radius;
	int segments;

protected:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep&);

	//bool CheckClientData();
	void StartPickStep(int);
	void ShowDialog();
	bool GetRegion(QString&, QString&);
	//void SecondSelect();
	void CreateFillet(const QString&, const QString&, const QString&, const QString&);

private:
	
	QString tmpObjString_first;
	QString elemSelString_first;
	QString tmpObjString_second;
	QString elemSelString_second;

private:
	ftrPrimaryObject* _primObj;

	modCDialogStep* _paramStep;
	edtKCommandObj* _cmdObj; // 1912, 239

	pslBasicPickStep* _meshStep;
	pslBasicPickStep* _eachStep[2];

	int ElementNumber;
};


#endif