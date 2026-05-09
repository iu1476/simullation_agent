/*   -*- mode: c++ -*-   */
#ifndef kbcCBCPropagator_h
#define kbcCBCPropagator_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kbcCBCPropagator.h
//
// Description:  BC propagator class definition.
//

// Includes

// Begin local includes

#include <cowArrayCOW.h>
#include <kprCPropagatingState.h>
#include <mdlPropagationStatus.h>

// Foward Declarations
class kbcCBC;
class kbcCBCState;

// Class definition

class kbcCBCPropagator
{
public:

    kbcCBCPropagator(const kbcCBC&);

    mdlListPropagationStatusEnm History() const;
    const cowList< kprCPropagatingState<kbcCBCState> >& ConstGetStates() const;

protected:
    void Modify(const kprCPropagatingState<kbcCBCState>&);
    void Deactivate(typTypeTag);
    void Propagate();
    void Perturb(typTypeTag);

    // Methods used by the constructor to execute propagation rules
    void PropagateGenAnalysisObject();
    void PropagatePerturbationObject();

private:

    typedef enum
    {
        INVALID_STEP,
        ALREADY_DEACTIVATED,
        CANNOT_DEACTIVATE_BASE,
        UNKNOWN_STATUS,
        INVALID_STATE
    } kprCPropErrorEnum;

    bool CheckFrequency(const int);
    void DeactivateBaseState(typTypeTag);
    bool CheckValidStep(typTypeTag);
    mdlPropagationStatusEnm GetInvalidStatus(typTypeTag);

    // This is the only method that is a required specialization
    // mostly so that the errors generated use type specific
    // nounage (ie "the LOAD cannot jump over the moon with you." )
    static void ErrorHandler(const kprCPropErrorEnum);

    bool created; // 0, 0
    cowList< kprCPropagatingState<kbcCBCState> > states; // 8, 2

    mdlPropagationStatusEnm status; // 40, 10
    const kbcCBC& eo; // 48, 6
    cowArrayCOW<kbcCBCState, cowVirtual<kbcCBCState> > eoState; // 56, 7

    cowList< kprCPropagatingState<kbcCBCState> > computedStates; // 72, 

    bool perturbation; // 104, 104
    mdlPropagationStatusEnm lastGeneralStatus; // 108, 27
    cowArrayCOW<kbcCBCState, cowVirtual<kbcCBCState> > lastGeneral; // 112, 14
    bool lastFrequencyDeactivated; // 128, 128
};

#endif /* kbcCBCPropagator_h */