/* -*- mode: c++ -*- */
#ifndef lbiKGeneralLoadCreateProc_h
#define lbiKGeneralLoadCreateProc_h

// Includes

// Begin local includes
#include <lbiKLabelMap.h>
#include <modCSubProcedure.h>
/*
#include <modCKeyinPointStep.h>
*/
#include <omuPrimTuple.h>

// Forward Declarations
class modCDialogStep;
class modCErrorStep;
class rgnKSelectRegionStep;
class lbiKMasterLoadCreateProc;

// Class definition
class lbiKGeneralLoadCreateProc : public modCSubProcedure
{
public:
    // Constructor and destructor:
    lbiKGeneralLoadCreateProc(
        lbiKMasterLoadCreateProc*,
        const QString&,
        const QString&,
        const int&
    );
    ~lbiKGeneralLoadCreateProc();

protected:
    // Inherited virtual methods for mode management:
    virtual void BackupHook(int);  // step in which Backup was requested
    virtual void InstallHook();  // procedure start-up data (not used)
    virtual void StepTerminatedHook(int); // current step (to be terminated)
    virtual void StartRegionSelectionStep();
    virtual void ProcessSelectedRegions();
    virtual void StartEditorDialogStep();
    virtual void StartErrorDialogStep(lbiKLabelEnm);// error step sequence number
    virtual void ValueChangedHook(int) { return; }


    modCDialogStep* editorStep; // 56, 7 editor dialog step
    int loadType;    // 64, 16 General type
    QString regionName;  // 72, 9; 80, 10 region name
    int regionSpc;  // 88, 22
    int regionDim; // 92, 23
    int regionParentDim;   // 96, 24 bit mask for region space (1/2/4 = 3D/2D/axisymm)

    // Methods for starting various steps of the procedure mode:
    // Command to generate datum temp variable
    virtual QString DatumCommand() { return QString(); }

    //Specific to the Rotational Inertial General type
    void PutAxisPoint1(omuPrimTuple&);
    void PutAxisPoint2(omuPrimTuple&);
    bool IsAxisPt1StepRequired();
    bool IsAxisPt2StepRequired();
    void IncreaseReturnDataSize(int&);
    void StartAxisPoint1Step();
    void StartAxisPoint2Step();
    void GetAxisPt1();
    void GetAxisPt2();
    bool IsGlobalZAxisUsed();

    // Members:
    modCDialogStep* createStep; // 104, 13 Create General dialog step
    rgnKSelectRegionStep* regionStep; // 112, 14 region-selection step
    modCErrorStep* errorStep;  // 120, 15 Error dialog step (temporary)

    //Step for entering the coordinates of the points on the
    //axis of a rotational inertial General

    /*todo
    modCKeyinPointStep* axisPoint1Step;
    modCKeyinPointStep* axisPoint2Step;
    */

    QString csysName; // 144, 18; 152, 19
    bool csysEdited;  // 160 Flag indicating csys is modified

    QString regionCmd;   // 168, 21; 176, 22 region command
    QString regionTmpCmd;// 184, 23; 192, 24 region temporaries command

    //Coordinates of the points on the axis of rotation of a
    //Rotational Inertial General
    double axisPt1X, axisPt1Y, axisPt1Z; // 200, 25; 208, 26; 216, 27
    double axisPt2X, axisPt2Y, axisPt2Z; // 224, 28; 232, 29; 240, 30
    bool axisPt1Edited, axisPt2Edited, useGlobalZAxis; // 248; 249; 250
};

#endif  // #ifdef lbiKGeneralCreateProc_h