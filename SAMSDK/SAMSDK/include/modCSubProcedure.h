/* -*- mode: c++ -*- */
#ifndef modCSubProcedure_h
#define modCSubProcedure_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: modCSubProcedure.h
//

// Includes

// Forward Declarations

class modCSubProceduresHub;
class modCStep;
class modCStrategy;
class atr_String;

// Begin local includes

#include <QString>

// Class definition

class modCSubProcedure
{
public:

    modCSubProcedure(modCSubProceduresHub* proc,
        const QString& objName,
        const QString& stpName,
        bool  onePoint = false);

    virtual ~modCSubProcedure();

    virtual void InstallHook();
    virtual void StepTerminatedHook(int seqNo) = 0;
    virtual void BackupHook(int);
    virtual void ValueChangedHook(int);
    virtual void OptionDataHook(const modCStep&);

protected:

    void ExecuteStep(modCStep* step, bool enableCancel = true, bool enableBackup = true);
    void EndMode();
    void PopStepStk();
    void ClearStepStk();

    void showStepErrorDialog(
        const QString& errorMsg,
        bool endTheMode = true,
        int backupAmount = 1);

    // Members
    QString objName; // 8, 1; 16, 2 interaction name, constraint name, etc.
    QString stepName; // 24, 3; 32, 4

    modCSubProceduresHub* masterProc; // 40, 5
    bool onePoint; // 48
};

#endif