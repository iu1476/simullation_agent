/* -*- mode: c++ -*- */
#ifndef edtKDeleteNodeProc_h
#define edtKDeleteNodeProc_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
//#include <edtKMeshEditProc.h>
#include <edtKModuleMeshEditProc.h>
#include <sesCSymConst.h>
// Forward Declarations

class SAMKCommandObj;
class rgnKSelectRegionStep;
class modCYesNoStep;
class gdyCompositeHitSet;
class pslBasicPickStep;
//
// Class definition
//

class edtKDeleteNodeProc : public edtKModuleMeshEditProc
{
public:
    // Constructors, Destructor
    edtKDeleteNodeProc();
    ~edtKDeleteNodeProc();

protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void CancelHook(const modCStep&);
    void BackupHook(const modCStep&);

    void IssueTheCommand(const gdyCompositeHitSet* hs, omuOnOffConst flag);
    void StartPickStep();
    void StartErrorStep(const QString&);

private:
    rgnKSelectRegionStep* selectRgnStep;      // 1896, 237 select nodes
    modCYesNoStep* confirmStep; // 1904, 238

    // Command Object
	SAMKCommandObj* cmdObj; // 1920, 240

	pslBasicPickStep* _meshStep;
};

#endif  // #ifdef edtKDeleteNodeProc_h