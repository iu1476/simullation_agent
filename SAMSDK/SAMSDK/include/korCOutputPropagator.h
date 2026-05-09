/*   -*- mode: c++ -*-   */
#ifndef korCOutputPropagator_h
#define korCOutputPropagator_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: korCOutputPropagator.h
//
// Description:  propagator definition
//

// Includes

// Begin local includes
#include <cowArrayCOW.h>
#include <korCOutput.h>
#include <kprCPropagatingState.h>
#include <mdlPropagationStatus.h>

// Forward declarations
class kprCProcedure;

// Class definition

class korCOutputPropagator
{
public:

    korCOutputPropagator(const korCOutput&);

    mdlListPropagationStatusEnm History() const;
    const cowList< kprCPropagatingState<korCOutputState> >& ConstGetStates() const;

protected:
    void Modify(const kprCPropagatingState<korCOutputState>&);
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
    mdlPropagationStatusEnm GetInvalidStatus(typTypeTag);

    // This is the only method that is a required specialization
    // mostly so that the errors generated use type specific
    // nounage (ie "the LOAD cannot jump over the moon with you." )
    static void ErrorHandler(const kprCPropErrorEnum);

    bool created;
    cowList< kprCPropagatingState<korCOutputState> > states;

    mdlPropagationStatusEnm status;
    const korCOutput& eo;
    cowArrayCOW<korCOutputState, cowVirtual<korCOutputState> > eoState;

    cowList< kprCPropagatingState<korCOutputState> > computedStates;

    bool perturbation;
    mdlPropagationStatusEnm lastGeneralStatus;
    cowArrayCOW<korCOutputState, cowVirtual<korCOutputState> > lastGeneral;
    bool lastFrequencyDeactivated;
};

#endif /* korCOutputPropagator_h */