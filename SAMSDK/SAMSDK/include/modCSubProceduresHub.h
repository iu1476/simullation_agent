/* -*- mode: c++ -*- */
#ifndef modCSubProceduresHub_h
#define modCSubProceduresHub_h

// Includes

// Forward Declarations

class modCSubProcedure;
class modCStep;
class modCErrorStep;

// Begin local includes

#include <modCProcedure.h>

// Class definition

class modCSubProceduresHub : public modCProcedure
{
public:

    modCSubProceduresHub();
    ~modCSubProceduresHub();

    // Public methods used in sub-procedures

    void SubProcExecuteStep(modCStep* step, bool enableCancel = true, bool enableBackup = true);
    void SubProcEndMode();
    void SubProcPopStepStk();
    void SubProcClearStepStk();
    virtual int CancelOKHook(int unsavedGuiData, QString& outConfirmationMsg);

    void StartErrorDialogStep(const int errorType);

    void SubProcShowStepErrorDialog(
        const QString& errorMsg,
        bool endTheMode = true,
        int backupAmount = 1);

    // Members:

    // Constants (for step sequence numbers)
    const int regionErrorStepSeqNo; // 1840, 460

protected:
    virtual void AddSpecialOptions();

    const int createStepSeqNo; // 1844, 461
    const int assemblyErrorStepSeqNo; // 1848, 462
    const int nyiErrorStepSeqNo; // 1852, 463

    modCSubProcedure* subProc;    // 1856, 232 Pointer to the sub-procedure
    modCErrorStep* errorStep;    // 1864, 233 Error dialog step (temporary)
};


#endif