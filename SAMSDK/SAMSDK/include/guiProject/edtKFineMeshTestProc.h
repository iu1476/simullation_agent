#ifndef edtKFineMeshTestProc_h
#define edtKFineMeshTestProc_h

#include <edtKMeshEditProc.h>

class edtKCommandObj;
class edtKEditMeshBasicStep;
class gdyCompositeHitSet;
class rgnKBasicSelectRgnStep;

class edtKFineMeshTestProc : public edtKMeshEditProc
{

public:
    // Constructors, Destructor
    edtKFineMeshTestProc();
    ~edtKFineMeshTestProc();

protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void StepValueChanged(const modCStep&);
    void CancelHook(const modCStep&);
    void BackupHook(const modCStep&);
	
private:

	void StartSelectStep();

	rgnKBasicSelectRgnStep* _selectStep; // 1904, 238

    edtKEditMeshBasicStep* basicStep; // SetParameter
    int m_SelectType;
    double m_MeshSize;
    // Command Object
    edtKCommandObj* cmdObj; // 1920, 240
};

#endif