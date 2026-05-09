/* -*- mode: c++ -*- */
#ifndef itnKConstraintEditProc_h
#define itnKConstraintEditProc_h

// Includes

// Begin local includes

#include <QString>
#include <modCSubProceduresHub.h>

// Forward Declarations

class modCErrorStep;
class modCStep;
class kcoCConstraint;

// Class definition

class visKAnalyticalFieldEditProc : public modCSubProceduresHub
{
public:

    // Constructor and destructor:

    visKAnalyticalFieldEditProc();
    ~visKAnalyticalFieldEditProc();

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


private:

    // Methods for starting the various steps of the procedure mode:

    void StartErrorDialogStep();

    // Members:

    modCErrorStep* errorStep; // 1872, 234 Error dialog step (temporary)

    QString	fieldName; // 1880, 235; 1888, 236
};

#endif  // #ifdef itnKConstraintEditProc_h