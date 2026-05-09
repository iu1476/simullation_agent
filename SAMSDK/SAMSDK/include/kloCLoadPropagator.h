/*   -*- mode: c++ -*-   */
#ifndef kloCLoadPropagator_h
#define kloCLoadPropagator_h


// Includes

// Begin local includes
#include <kloCLoad.h>
#include <cowArrayCOW.h>
#include <kprCPropagatingState.h>
#include <mdlPropagationStatus.h>

// Forward declarations

// Class definition

class kloCLoadPropagator
{
public:

    kloCLoadPropagator(const kloCLoad&);

    mdlListPropagationStatusEnm History() const;
    const cowList< kprCPropagatingState<kloCLoadState> >& ConstGetStates() const;

protected:
    void Modify(const kprCPropagatingState<kloCLoadState>&);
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

    bool created;
    cowList< kprCPropagatingState<kloCLoadState> > states;

    mdlPropagationStatusEnm status;
    const kloCLoad& eo;
    cowArrayCOW<kloCLoadState, cowVirtual<kloCLoadState> > eoState;

    cowList< kprCPropagatingState<kloCLoadState> > computedStates;

    bool perturbation;
    mdlPropagationStatusEnm lastGeneralStatus;
    cowArrayCOW<kloCLoadState, cowVirtual<kloCLoadState> > lastGeneral;
    bool lastFrequencyDeactivated;
};

#endif /* kloCLoadPropagator_h */