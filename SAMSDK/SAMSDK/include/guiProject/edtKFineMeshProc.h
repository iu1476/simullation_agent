#ifndef edtKFineMeshProc_h
#define edtKFineMeshProc_h

#include <edtKMeshEditProc.h>

class SAMKCommandObj;
class edtKEditMeshBasicStep;
class gdyCompositeHitSet;

class edtKFineMeshProc : public edtKMeshEditProc
{

public:
    // Constructors, Destructor
    edtKFineMeshProc();
    ~edtKFineMeshProc();

protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void StepValueChanged(const modCStep&);
    void CancelHook(const modCStep&);
    void BackupHook(const modCStep&);

private:
    edtKEditMeshBasicStep* basicStep; // SetParameter
    int m_SelectType;
    double m_MeshSize;
    // Command Object
	SAMKCommandObj* cmdObj; // 1920, 240
};

#endif