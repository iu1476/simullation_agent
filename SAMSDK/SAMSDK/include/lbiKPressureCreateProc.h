/* -*- mode: c++ -*- */
#ifndef lbiKPressureCreateProc_h
#define lbiKPressureCreateProc_h

// Includes

// Begin local includes
#include <lbiKLabelMap.h>
#include <modCSubProcedure.h>
/*todo
#include <modCKeyinPointStep.h>
*/
#include <omuPrimTuple.h>
#include <lbiKGeneralLoadCreateProc.h>

// Forward Declarations
class modCDialogStep;
class modCErrorStep;
class rgnK_SelectRegionStep;
class lbiKMasterLoadCreateProc;

// Class definition
class lbiKPressureCreateProc : public lbiKGeneralLoadCreateProc
{
public:
    // Constructor and destructor:
    lbiKPressureCreateProc(
        lbiKMasterLoadCreateProc*,
        const QString&,
        const QString&,
        const int&
    );
    ~lbiKPressureCreateProc();

protected:
    // Inherited virtual methods for mode management:
    virtual void InstallHook();  // procedure start-up data (not used)
    virtual void StepTerminatedHook(int); // current step (to be terminated)
    virtual void StartEditorDialogStep();// error step sequence number

    // Reference point
    virtual void StartRefPointSelectionStep();
    virtual void ProcessSelectedRefPoint();
    virtual QString RefPointCommand();

    // Members:
    rgnKSelectRegionStep* refPointStep; // 256, 32
    QString refPointName;  // 264, 33; 272, 34
    QString refPointTmpCmd; // 280, 35; 288, 36
    QString refPointCmd; // 296, 37; 304, 38
    bool refPointEdited; // 312
};

#endif  // #ifdef lbiKPressureCreateProc_h