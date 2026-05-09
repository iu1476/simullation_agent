/* -*- mode: c++ -*- */
#ifndef edtKSelectNodesToDirectionProc_h
#define edtKSelectNodesToDirectionProc_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <edtKModuleMeshEditProc.h>
#include <sesCSymConst.h>

// Forward Declarations

class edtKCommandObj;
class modCYesNoStep;
class gdyCompositeHitSet;
class gdyEditor;
class bmgMeshEditor;
class pslBasicPickStep;
//
// Class definition
//

class edtKSelectNodesToDirectionProc : public edtKModuleMeshEditProc
{
public:
    // Constructors, Destructor
    edtKSelectNodesToDirectionProc();
    ~edtKSelectNodesToDirectionProc();

protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void CancelHook(const modCStep&);
    void BackupHook(const modCStep&);

    void StartPickStep(int);
    void ClearStepStk();
	//void GetpickElemLabels();

private:
	pslBasicPickStep* nodeStep;
	pslBasicPickStep* PickStep[2];
	modCYesNoStep* ElementConfirmStep; // 2072, 259
    // Command Object
    edtKCommandObj* cmdObj; // 1920, 240

	uint NodeIDs[2];
	int stepNumber;

	enum
	{
		ElementConfirmEnm = 388,
		InvertedWarnEnm,
		BackupEnm,
		ErrorEnm
	};
};

#endif  // #ifdef edtSelectTwoNodesProc_h