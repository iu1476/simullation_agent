/* -*- mode: c++ -*- */
#ifndef kprKSteadyStateModalStepIntObj_h
#define kprKSteadyStateModalStepIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kprKSteadyStateModalStepIntObj.h
//
// Description:  Steady State Dynamics, ModalStep interface object.
//

// Includes

// Begin Local Includes

#include <kprKAnalysisStepIntObj.h>
#include <kprCSteadyStateModalStep.h>

// Forward declarations 


// Class definition

class kprKSteadyStateModalStepIntObj : public kprKAnalysisStepIntObj
{
public:

    // Construct with mdb.model['name'].step['name'] context

    kprKSteadyStateModalStepIntObj(
        const basNewModelShortcut&, const kprKStepShortcut&);
    ~kprKSteadyStateModalStepIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetParameters(omuArguments&);

    // Member functions

    omuPrimitive* GetFrequencyRange();

    omuPrimitive* GetCompositeDamping();
    omuPrimitive* GetDirectDamping();
    omuPrimitive* GetRayleighDamping();
    omuPrimitive* GetStructuralDamping();
    omuPrimitive* GetDirectDampingByFrequency();
    omuPrimitive* GetRayleighDampingByFrequency();
    omuPrimitive* GetStructuralDampingByFrequency();
    omuPrimitive* GetScale() const;
    omuPrimitive* GetSubdivideUsingEigenfrequencies() const;

    static const char* TypeName();
protected:

    const kprCSteadyStateModalStep& ConstGetSteadyStateModalStep() const;
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[11];
};

#endif  // #ifdef kprKSteadyStateModalStepIntObj_h