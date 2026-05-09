/* -*- mode: c++ -*- */

#ifndef edtKDeleteElementProc_h
#define edtKDeleteElementProc_h

//
// Begin Local Includes
//
//#include <edtKMeshEditProc.h>
#include <cowListInt.h>
#include <omiBlkBitVect.h>
#include <edtKModuleMeshEditProc.h>
// Forward Declarations

class SAMKCommandObj;
class rgnKBasicSelectRgnStep;
class edtKDeleteElementOpts;
class pslBasicPickStep;
//
// Class definition
//

class edtKDeleteElementProc : public edtKModuleMeshEditProc
{
public:
    // Constructors, Destructor
    edtKDeleteElementProc();
    ~edtKDeleteElementProc();

protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void CancelHook(const modCStep&);
    void BackupHook(const modCStep&);
    void StepValueChanged(const modCStep&);

private:
    void HighlightUnrefNodes(bool tf);

    void StartSelectStep();

    bool CheckReinforcements();

    bool InvalidNativeDelete(bool&);

    void SendCommand();
    void SendCommand(QString&, QString&);

    cowListInt* selectedElemIds; // 1896, 237

    rgnKBasicSelectRgnStep* _selectStep; // 1904, 238

	SAMKCommandObj* _cmdObj; // 1912, 239
    edtKDeleteElementOpts* _highlightOpts; // 1920, 240
    // todo void* 1928, 241
    bool _deleteUnrefNodes; // 1936

    omiBlkBitVect _undeletableElemIds; // 1944

	pslBasicPickStep* _meshStep;
};

#endif