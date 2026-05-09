/* -*- mode: c++ -*- */
#ifndef lbiKLoadMasterEditProc_h
#define lbiKLoadMasterEditProc_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: lbiKLoadMasterEditProc.h
//
// Description:
//
//    This class, derived from the modCPickProcedure class, is designed for the
//    MasterEdit Load procedure mode of the Load/BC/IC module.
//

// Includes

// Begin local includes
#include <modCSubProceduresHub.h>
#include <lbiKLabelMap.h>

// Forward Declarations
class modCDialogStep;
class modCErrorStep;

// Class definition
class lbiKMasterLoadEditProc : public modCSubProceduresHub
{
public:
    lbiKMasterLoadEditProc();
    ~lbiKMasterLoadEditProc();

protected:
    // Inherited virtual methods for mode management:
    void InstallHook(const omuPrimitive*);  // procedure start-up data (not used)
    void StepTerminatedHook(const modCStep&); // current step (to be terminated)
    void BackupHook(const modCStep&);
    virtual void OptionDataHook(const modCStep&);
    virtual void ValueChangedHook(const modCStep&);

private:
    // Members:
    void StartErrorDialogStep(lbiKLabelEnm);
};

#endif