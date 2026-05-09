/* -*- mode: c++ -*- */
#ifndef sctKQueryBaseProc_h
#define sctKQueryBaseProc_h

//
// Begin Local Includes
//
#include <modCPickProcedure.h>

//
// Forward declarations
//
class modCErrorStep;
class modCYesNoStep;
class pslPickStep;
class mgtQueryPropertyEditor;

//
// Class definition
//
class sctKQueryBaseProc : public modCPickProcedure
{
public:
    sctKQueryBaseProc();
    ~sctKQueryBaseProc();

    // 
    virtual void ShowPickedRegionTriad() = 0;
    virtual void ConfigurePickStep() = 0;
    virtual void GetPickStepPrompt(QString&) = 0;

protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void StepAbortHook(const modCStep&);
    void BackupHook(const modCStep&);
    void CancelHook(const modCStep&);
    void DisplayError(const QString& err_string);

    mgtQueryPropertyEditor* ConfigureQueryEditor();

    void ExecutePickStep();

    modCErrorStep* errorStep;
    pslPickStep* pickStep;

};

#endif  // #ifdef sctKQueryBaseProc_h