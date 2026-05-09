/* -*- mode: c++ -*- */
#ifndef lbiKMasterLoadCreateProc_h
#define lbiKMasterLoadCreateProc_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: lbiKMasterLoadCreateProc.h
//
// Description:
//
//    This class, derived from the modCPickProcedure class, is designed for the
//    Create Load procedure mode of the Load/BC/IC module.
//

// Includes

// Begin local includes
#include <modCSubProceduresHub.h>
#include <lbiKLabelMap.h>

// Forward Declarations
class modCDialogStep;
class modCErrorStep;

// Class definition
class lbiKMasterLoadCreateProc : public modCSubProceduresHub
{
public:
    lbiKMasterLoadCreateProc();
    ~lbiKMasterLoadCreateProc();

protected:
    // Inherited virtual methods for mode management:
    void InstallHook(const omuPrimitive*);   // procedure start-up data (not used)
    void StepTerminatedHook(const modCStep&); // current step (to be terminated)
    void BackupHook(const modCStep&);
    virtual void OptionDataHook(const modCStep&);
    virtual void ValueChangedHook(const modCStep&);

private:
    // Members:
    void StartErrorDialogStep(lbiKLabelEnm);

    modCDialogStep* createStep; // 1872, 234 Create dialog step
    int loadType; // 1880, 470
    QString loadName;  // 1888, 236; 1896, 237
    QString stepName; // 1904, 238; 1912, 239
};
#endif