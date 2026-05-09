/* -*- mode: c++ -*- */
#ifndef modCStepReceiver_h
#define modCStepReceiver_h

// File Name: modCStepReceiver.h
// 
// Description:
//
//     The StepReceiver class serves as the base class step call when they are
//     terminating.  The main derived class called is the procedure though
//     other class can receiver termination notification e.g the FlipFlopStep
#include <assert.h>

//
// Begin Local Includes
//
#include <modCMode.h>
//
// Class definition
//

class modCStep;
class modCFlipFlopStep;

class modCStepReceiver
{
public:
    virtual ~modCStepReceiver();

    //  Mthds called by steps when they are done or have change in value

    virtual void StepTerminated(const modCStep&) = 0;
    virtual void StepValueChanged(const modCStep&) = 0;
    virtual void StepAbort(const modCStep&) = 0;

    //Mthds to suspend and restore the prompt option button in the prompt area
    virtual bool ValidateInput() = 0;
    virtual void SuspendOption() = 0;
    virtual void ResumeOption() = 0;

    //Mthd to end the mode successfully 
    virtual void EndMode() = 0;

    //Mthd to check first step
    virtual bool FirstStep(const modCStep&) = 0;

    //Mthd informing of flip about to occur
    //Can be used to pass data between flip flop steps prior to flipping
    virtual void FlippingHook(
        const modCFlipFlopStep& _ffStep, //flipflop step doing the flipping
        const modCStep& _flippedStep     //step being flipped out
    );

protected:
    modCStepReceiver();

};

#endif  // #ifdef modCStepReceiver_h
