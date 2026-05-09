#ifndef edtKMeshRefineProc_h
#define edtKMeshRefineProc_h

#include <edtKModuleMeshEditProc.h>
#include <edtKMeshEditProc.h>
class edtKCommandObj;
class gdyCompositeHitSet;
class rgnKBasicSelectRgnStep;
class edtKEditMeshBasicStep;

class pslBasicPickStep;
class SAMKCommandObj;

class edtKMeshRefineProc : public edtKModuleMeshEditProc
{

public:
    // Constructors, Destructor
    edtKMeshRefineProc();
    ~edtKMeshRefineProc();

protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void StepValueChanged(const modCStep&);
    void CancelHook(const modCStep&);
    void BackupHook(const modCStep&);
	
private:
	void ShowDialog();
	void SendCommand();
	void StartSelectStep(int);
	void MeshRefine(const QString& tmpObjString, const QString& elemSelString);

	int m_selectType;
	int m_RefinementLevels;
	int m_SizeControl;
	double m_RefinementSize;

	//edtKEditMeshBasicStep* basicStep;
	rgnKBasicSelectRgnStep* _selectStep; // 1904, 238
	modCDialogStep* _paramStep;

private:
	SAMKCommandObj* cmdObj;
	pslBasicPickStep* _pickStep;
};
#endif