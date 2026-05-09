/* -*- mode: c++ -*- */
#ifndef itnKConstraintEditProc_h
#define itnKConstraintEditProc_h

// Includes

// Begin local includes

#include <QString>
#include <itnKProcedure.h>

// Forward Declarations

class modCErrorStep;
class modCStep;
class kcoCConstraint;

// Class definition

class itnKConstraintEditProc : public itnKProcedure
{
public:

    // Constructor and destructor:

    itnKConstraintEditProc();
    ~itnKConstraintEditProc();

protected:

    // Inherited virtual methods for mode management:

    void
        InstallHook(
            const omuPrimitive*	// procedure start-up data
        ),
        StepTerminatedHook(
            const modCStep&		// current step (to be terminated)
        ),
        BackupHook(
            const modCStep&
        );

    virtual void HighlightOrigObject();
    virtual void DehighlightOrigObject();
    void SetOrigRegion(const kcoCConstraint& constraint, bool turnOnPartInst);

private:

    // Methods for starting the various steps of the procedure mode:

    void StartErrorDialogStep();

    // Members:

    modCErrorStep* errorStep; // 1872, 234 Error dialog step (temporary)

    QString	constrName; // 1880, 235; 1888, 236
};

#endif  // #ifdef itnKConstraintEditProc_h