#ifndef edtKReverseNormalsProc_h
#define edtKReverseNormalsProc_h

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

class edtKReverseNormalsProc : public edtKModuleMeshEditProc
{
public:
	// Constructors, Destructor
	edtKReverseNormalsProc();
	~edtKReverseNormalsProc();

protected:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep&);

	void ClearStepStk();
	void StartPickStep(int);
	bool GetRegion(QString&, QString&);
	void createCmd(const QString&, const QString&, int);

private:
	
	void ToggleShadedDisplay(bool tf);

	QString tmpObjString_first;
	QString elemSelString_first;
	QString tmpObjString_second;
	QString elemSelString_second;

private:
	
	modCDialogStep* _paramStep;
	edtKCommandObj* _cmdObj; // 1912, 239

	pslBasicPickStep* _meshStep;
	pslBasicPickStep* _eachStep[2];
	modCYesNoStep* ElementConfirmStep;
	//int ElementNumber;


	enum
	{
		ElementConfirmEnm = 388,
		InvertedWarnEnm,
		BackupEnm,
		ErrorEnm
	};
};


#endif