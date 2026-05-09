/* -*- mode: c++ -*- */
#ifndef mmgGStep_h
#define mmgGStep_h


//
// Begin Local Includes
//
#include <modCStep.h>

//
// Forward Declarations
//
class mmgGProcedure;

//
// Class definition
//

/**
 *  This class is the base class for steps used in a GUI procedure.
 */

class mmgGStep : public modCStep
{
private:
    // Intentionally suppress generation of copy constructor and
    // assignment operator.
    mmgGStep(const mmgGStep&);
    mmgGStep& operator=(const mmgGStep&);

public:
    /// Constructor.
    mmgGStep(
        const QString& prompt, ///< Prompt.
        mmgGProcedure* owner      ///< Owner.
    );

    /// Destructor.
    virtual ~mmgGStep();

    virtual void Execute(const modCMethodFactory*, modCStepReceiver*);
    virtual void Done(modCMethod*);
    virtual void ValueChanged(modCMethod*);
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    /// Called to execute the steps returned by getFirstStep and getNextStep.
    virtual void onExecute();

    /// Called when the step completes.
    virtual void onDone();

    /// Called when the step's value changes.
    virtual void onValueChanged();

    /// Called when the step is cancelled.
    virtual void onCancel();

    /// Called when the step is suspended.
    virtual void onSuspend();

    /// Called when the step is resumed.
    virtual void onResume();

    /// Allows a step to reset any of its data (if needed) when looping.
    virtual void reset();

    /// Returns a string spedifying the type of the step, to be written by derived classes.
    virtual char* getType();

protected:
    mmgGProcedure* procMode;
};
#endif