/* -*- mode: c++ -*- */
#ifndef edtKSelectOneNodeProc_h
#define edtKSelectOneNodeProc_h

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

class edtKSelectOneNodeProc : public edtKModuleMeshEditProc
{
public:
	// Constructors, Destructor
	edtKSelectOneNodeProc();
	~edtKSelectOneNodeProc();

protected:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep&);

	void StartPickStep();
	void ClearStepStk();

private:
	pslBasicPickStep* selectStep;      // 1896, 237 select nodes
	modCYesNoStep* confirmStep; // 1904, 238

	// Command Object
	edtKCommandObj* cmdObj; // 1920, 240
	int stepNumber;
};

#endif  // #ifdef edtSelectNodeProc_h