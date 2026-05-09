/* -*- mode: c++ -*- */
#ifndef modCErrorStep_h
#define modCErrorStep_h

// Begin Local Includes
#include <modCDialogStep.h>

// Forward Declarations.
class modCProcedure;
class omuPrimTuple;
class QString;
class SAMStringTarget;
class SAMIntTarget;

// Class definition
class modCErrorStep : public modCDialogStep
{
public:
    // Constructors, Destructor
    // ctor for log based error 
    modCErrorStep(
        modCProcedure* proc,
        const QString& formName,
        const QString& errormsg,
        int log,
        const QString& logName,
        int seqNo
    );

    //ctor for regular error dialog
    modCErrorStep(
        modCProcedure* proc,
        const QString& formName,
        const QString& errormsg,
        int seqNo
    );

    ~modCErrorStep();

    // Set the dialog modality.
    void setModal(bool modal = true);

    // Set the message.
    void setMessage(const QString& msg);

    ////////////////////////////////////////////////////
    // Virtual methods
    virtual void Execute(const modCMethodFactory*, modCStepReceiver*);
    virtual void Suspend();
    virtual void Cancel();
    virtual void Resume();
    virtual void Done(modCMethod*);

protected:
    modCProcedure* procedure;
    SAMStringTarget* message;
    SAMIntTarget* modal;
};

#endif  // #ifdef modCErrorStep_h