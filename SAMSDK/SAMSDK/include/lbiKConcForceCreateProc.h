/* -*- mode: c++ -*- */
#ifndef lbiKConcForceCreateProc_h
#define lbiKConcForceCreateProc_h

// Includes

// Begin local includes
#include <lbiKGeneralLoadCreateProc.h>
#include <omuVarrayPtr.h>

// Forward Declarations
class pslCsysPickStep;


// Class definition
class lbiKConcForceCreateProc : public lbiKGeneralLoadCreateProc
{
public:
    // Constructor and destructor:
    lbiKConcForceCreateProc(
        lbiKMasterLoadCreateProc*,
        const QString&,
        const QString&,
        const int&
    );
    ~lbiKConcForceCreateProc();

protected:
    // Inherited virtual methods for mode management:
    virtual void InstallHook();
    virtual void OptionDataHook(const modCStep&);
    virtual void StepTerminatedHook(int); // current step (to be terminated)
    virtual void StartEditorDialogStep();
    virtual QString DatumCommand();

    void StartLocalCoordinatesStep(omuVarrayPtr&);
    void StartLocalCoordinatesStep();
    QString GetCsysName(int, int) const;

private:
    QString modeName; // 256, 32; 264, 33
    pslCsysPickStep* localCoordinatesStep; // 272, 34
    pslCsysPickStep* csysValidStep; // 280, 35 Last valid pick step for csys

};
#endif  // #ifdef lbiKConcForceCreateProc_h