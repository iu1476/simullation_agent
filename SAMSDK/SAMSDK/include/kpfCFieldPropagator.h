/*   -*- mode: c++ -*-   */
#ifndef kpfCFieldPropagator_h
#define kpfCFieldPropagator_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kpfCFieldPropagator.h
//
// Description:  Field propagator definition for kernel.
//

// Includes

// Begin local includes
#include <kpfCField.h>
#include <cowArrayCOW.h>
#include <kprCPropagatingState.h>
#include <mdlPropagationStatus.h>

// Forward declarations

// Class definition

class kpfCFieldPropagator  
{
public:

    kpfCFieldPropagator(const kpfCField&);

    mdlListPropagationStatusEnm History() const;
    const cowList< kpfCStateQuad >&
                                  ConstGetStates() const;

protected:
    void Modify(kpfCStateQuad &);
    void Deactivate(typTypeTag, bool adiabatic);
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

    bool CheckFrequency( const int );
    void DeactivateBaseState(typTypeTag );
    bool CheckValidStep( typTypeTag, bool adiabatic );
    mdlPropagationStatusEnm GetInvalidStatus(typTypeTag);

    // This is the only method that is a required specialization
    // mostly so that the errors generated use type specific
    // nounage (ie "the LOAD cannot jump over the moon with you." )
    static void ErrorHandler( const kprCPropErrorEnum );

    bool created;
    cowList< kpfCStateQuad > states;

    mdlPropagationStatusEnm status;
    const kpfCField &eo;
    cowArrayCOW<kpfCFieldState, cowVirtual<kpfCFieldState> > eoState;

    cowList< kpfCStateQuad > computedStates;

    bool perturbation;
    mdlPropagationStatusEnm lastGeneralStatus;
    cowArrayCOW<kpfCFieldState, cowVirtual<kpfCFieldState> > lastGeneral;
    bool lastFrequencyDeactivated, isCoupledAnalysis;
};

#endif /* kpfCFieldPropagator_h */

