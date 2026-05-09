/* -*- mode: c++ -*- */
#ifndef itnKDAATiedSurfacesEditProc_h
#define itnKDAATiedSurfacesEditProc_h

// Includes

// Forward Declarations
class modCYesNoStep;

// Begin local includes
#include <QString>
#include <itnKMasterSlaveEditProc.h>

// Class definition
class itnKDAATiedSurfacesEditProc : public itnKMasterSlaveEditProc
{
public:

    itnKDAATiedSurfacesEditProc(
        itnKProcedure* proc,
        const QString& tieName
    );

    ~itnKDAATiedSurfacesEditProc();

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