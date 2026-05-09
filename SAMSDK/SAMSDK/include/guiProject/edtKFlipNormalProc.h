#ifndef edtKFlipNormalProc_h
#define edtKFlipNormalProc_h

//#include <modCPickProcedure.h>
#include <edtKModuleMeshEditProc.h>
#include <cowListInt.h>
#include <omiBlkBitVect.h>
class ftrPrimaryObject;
class ftrFeatureList;
class gdyEditor;
class bmgMeshEditor;
class mgtCommandObj;
class pslBasicPickStep;
class modCYesNoStep;
class modCErrorStep;
class modCWarningStep;

//
// Class definition
//

class edtKFlipNormalProc : public edtKModuleMeshEditProc
{
public:
	// Constructors, Destructor
	edtKFlipNormalProc();
	~edtKFlipNormalProc();

protected:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep&);

	void ClearStepStk();
	void StartPickStep();
	bool IssueTheCommand();

private:
	
	void ToggleShadedDisplay(bool tf);

private:

	pslBasicPickStep* meshStep;
	//int ElementNumber;
	mgtCommandObj* mgtCmdObj;

	enum
	{
		ElementConfirmEnm = 388,
		InvertedWarnEnm,
		BackupEnm,
		ErrorEnm
	};
};


#endif