/* -*- mode: c++ -*- */
#ifndef modCStep_h
#define modCStep_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCMethodReceiver.h>
#include <QString>

//
// Forward Declarations.
//

class modCStepReceiver;
class modCMethodFactory;
//
// Class definition
//

class modCStep : public modCMethodReceiver
{
public:
    // Constructors, Destructor

    virtual ~modCStep();

    // 
    // Required interface steps must support.
    //
    virtual void Execute(const modCMethodFactory*, modCStepReceiver*) = 0;
    virtual void Cancel() = 0;
    virtual void Suspend() = 0;
    virtual void Resume() = 0;

    // CommitData is used to force the step  to commit the data
    // It should pass on the responsibility to the method 
    // This will trigger a value changed and processing of the
    // committed dats should wait until the value changed

    virtual void CommitData();


    //  virtual method allowing derived steps to control backup, if necessary.
    //  Backup will usually return true allowing for the procedure to perform
    //  the backup but in the case of the composite step, itwill reimplement
    //  backup to control backup.

    //
    // Method Receiver interface
    //
    // Done is a required interface. must be implemented
    virtual void Done(modCMethod*) = 0;

    // The others are optional
    virtual void DirectManipulation(
        DirectManipReason,	     // Reason the DirectManip method is called
        modCMethod*	             // which method
    );

    virtual void ValueChanged(modCMethod*);

    int GetSequence() const {
        return sequenceNumber;
    };

    virtual int Backup();

    // Clear highlighted entities.  Does not refresh the scene.
    // To be implemented by derived classes.
    //
    virtual void ClearHighlights() const;

    /// Methods to get/set the step's prompt.
    virtual void setPrompt(const QString& newPrompt);
    virtual QString getPrompt() const;


protected:
    modCStep(int sequence = 0);

    modCStepReceiver* rcvr;        // 8, 1, rcvr that this step reports to.
    int sequenceNumber; // 16, 4

private:
    QString prompt; // 24, 3; 32, 4

};
#endif  // #ifdef modCStep_h
