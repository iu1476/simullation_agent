/* -*- mode: c++ -*- */
#ifndef kprKSteadyStateDirectIntObj_h
#define kprKSteadyStateDirectIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kprKSteadyStateDirectIntObj.h
//
// Description:  Steady State Dynamics, Direct interface object.
//

// Includes

// Begin Local Includes

#include <kprKAnalysisStepIntObj.h>
#include <kprCSteadyStateDirectStep.h>

// Forward declarations 


// Class definition

class kprKSteadyStateDirectStepIntObj: public kprKAnalysisStepIntObj
{
  public:

    // Construct with mdb.model['name'].step['name'] context

    kprKSteadyStateDirectStepIntObj(
        const basNewModelShortcut&, const kprKStepShortcut&);
   ~kprKSteadyStateDirectStepIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetParameters(omuArguments&);

    // Member functions

    omuPrimitive* GetFactorization();
    omuPrimitive* GetFrequencyRange();
    omuPrimitive* GetScale() const;
    omuPrimitive* GetSubdivideUsingEigenfrequencies() const;
    omuPrimitive* GetFrictionDamping();
    
    static const char* TypeName();
  protected:

    const kprCSteadyStateDirectStep& ConstGetSteadyStateDirectStep() const;

    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[6];
};

#endif  // #ifdef kprKSteadyStateDirectStepIntObj_h



