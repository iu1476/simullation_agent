/* -*- mode: c++ -*- */
#ifndef itnKTiedSurfacesEditProc_h
#define itnKTiedSurfacesEditProc_h

// Includes

// Forward Declarations
class modCYesNoStep;

// Begin local includes
#include <QString>
#include <itnKMasterSlaveEditProc.h>

// Class definition
class itnKTiedSurfacesEditProc : public itnKMasterSlaveEditProc
{
public:

    itnKTiedSurfacesEditProc(
        itnKProcedure* proc,
        const QString& tieName
    );

    ~itnKTiedSurfacesEditProc();

    virtual void InstallHook();
    virtual void StepTerminatedHook(int seqNo);

protected:

    virtual void StartRegion1SelectionStep();
    virtual void StartRegion2SelectionStep();
    virtual void StartEditorDialogStep();

    void StartRealRegion1SelectionStep();

    modCYesNoStep* mstrRegionOptionsStep; // 312, 29
    bool masterIsSurface; // 320
    bool slaveIsSurface; // 321
};

#endif