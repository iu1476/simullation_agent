#ifndef edtKNewBeamOffsetProc_h
#define edtKNewBeamOffsetProc_h

#include <edtKModuleMeshEditProc.h>

class edtKCommandObj;
class gdyCompositeHitSet;
class rgnKBasicSelectRgnStep;
class edtKEditMeshBasicStep;


class pslBasicPickStep;

class edtKBeamOffsetProc : public edtKModuleMeshEditProc
{

public:
    // Constructors, Destructor
    edtKBeamOffsetProc();
    ~edtKBeamOffsetProc();

protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void StepValueChanged(const modCStep&);
    void CancelHook(const modCStep&);
    void BackupHook(const modCStep&);
	
private:

	void ShowDialog();
	void SendCommand();
	void StartSelectStep();
	void BeamOffset(const QString& tmpObjString, const QString& elemSelString);

	bool b_autoOrient;
	int b_direction;
	bool b_autoOffset;

	//edtKEditMeshBasicStep* basicStep;
	rgnKBasicSelectRgnStep* _selectStep; // 1904, 238
	modCDialogStep* _paramStep;

    // Command Object
    edtKCommandObj* cmdObj; // 1920, 240

private:
	pslBasicPickStep* _pickStep;
};

#endif