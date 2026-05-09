#ifndef edtKNewCreateElementProc_h_
#define edtKNewCreateElementProc_h_

// Begin Local Includes
#include <edtKMeshEditProc.h>

// Forward Declarations
class SAMKCommandObj;
class shpShape;
class pslBasicPickStep;
class modCYesNoStep;
class modCErrorStep;
class modCWarningStep;

class edtKNewCreateElementProc : public edtKMeshEditProc
{
public:

    edtKNewCreateElementProc();
    ~edtKNewCreateElementProc();

private:

    // Undefined copy and assignment
    edtKNewCreateElementProc(edtKNewCreateElementProc&);
    edtKNewCreateElementProc& operator=(edtKNewCreateElementProc&);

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
	SAMKCommandObj* CmdObj; // 1896, 237
    pslBasicPickStep* PickStep[20]; // 1904, 238
    pslBasicPickStep* FirstPickStep; // 2064, 258
    modCYesNoStep* ElementConfirmStep; // 2072, 259
    modCErrorStep* ErrorStep; // 2080, 260
    modCWarningStep* WarningStep; // 2088, 261

    int NodeNumber; // 2096, 524
    uint NodeIDs[20]; // 2100, 525
    int MeshInstanceID; // 2180, 545
	bool intersectNode = true;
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