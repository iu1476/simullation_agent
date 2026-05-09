#ifndef edtKMeshRebuildProc_h
#define edtKMeshRebuildProc_h

#include <edtKMeshEditProc.h>
#include <edtKModuleMeshEditProc.h>
class edtKCommandObj;
class gdyCompositeHitSet;
class rgnKBasicSelectRgnStep;
class edtKEditMeshBasicStep;

class pslBasicPickStep;
class edtKMeshRebuildProc : public edtKModuleMeshEditProc
{
public:
    // Constructors, Destructor
    edtKMeshRebuildProc();
    ~edtKMeshRebuildProc();

protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void StepValueChanged(const modCStep&);
    void CancelHook(const modCStep&);
    void BackupHook(const modCStep&);
	
private:

	void getElementSize();
	void ShowDialog();
	void SendCommand();
	void StartSelectStep();
	void MeshRebuild(const QString& tmpObjString, const QString& elemSelString);

	double m_RebuildMeshSize;
	bool m_KeepBoundary;
	double m_OriginalSize;

	//edtKEditMeshBasicStep* basicStep;
	rgnKBasicSelectRgnStep* _selectStep; // 1904, 238
	modCDialogStep* _paramStep;

    // Command Object
    edtKCommandObj* cmdObj; // 1920, 240


private:
	pslBasicPickStep* _pickStep;
};
#endif