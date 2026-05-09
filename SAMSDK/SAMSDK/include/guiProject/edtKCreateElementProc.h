#ifndef edtKCreateElementProc_h_
#define edtKCreateElementProc_h_

// Begin Local Includes
//#include <edtKMeshEditProc.h>
#include <edtKModuleMeshEditProc.h>

// Forward Declarations
class SAMKCommandObj;
class shpShape;
class pslBasicPickStep2;
class pslBasicPickStep;
class modCYesNoStep;
class modCErrorStep;
class modCWarningStep;

class edtKCreateElementProc : public edtKModuleMeshEditProc
{
public:

    edtKCreateElementProc();
    ~edtKCreateElementProc();

private:

    // Undefined copy and assignment
    edtKCreateElementProc(edtKCreateElementProc&);
    edtKCreateElementProc& operator=(edtKCreateElementProc&);

    // Standard procedure hooks
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void CancelHook(const modCStep&);
    void BackupHook(const modCStep&);
    void StepValueChanged(const modCStep&);
    void ClearStepStk();
    // Class methods
    void StartErrorStep(const QString&, int seq = -1);
    void StartPickStep(int num);
    void SetPickPrompt(int num) const;
    const shpShape* GetShape() const;
    void DrawElementUnderConstruction(int nNodesPicked) const;
    void ToggleShadedDisplay(bool tf);

    // Data Members
	SAMKCommandObj* cmdObj; // 1896, 237
    pslBasicPickStep* PickStep[20]; // 1904, 238
    pslBasicPickStep* FirstPickStep; // 2064, 258
	//pslBasicPickStep2* BeamPickStep;
    modCYesNoStep* ElementConfirmStep; // 2072, 259
    modCErrorStep* ErrorStep; // 2080, 260
    modCWarningStep* WarningStep; // 2088, 261
	pslBasicPickStep* ToggleStep;
    int NodeNumber; // 2096, 524
    uint NodeIDs[20]; // 
    int MeshInstanceID; // 2180, 545
	bool intersectNode;
    enum
    {
        PickNodeEnm = 333,
        ElementConfirmEnm = 388,
        InvertedWarnEnm,
        BackupEnm,
        ErrorEnm
    };


};


#endif
