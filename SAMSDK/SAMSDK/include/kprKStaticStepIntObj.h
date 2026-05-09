/* -*- mode: c++ -*- */
#ifndef kprKStaticStepIntObj_h
#define kprKStaticStepIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kprKStaticStepIntObj.h
//
// Description:  StaticStep interface object.
//

// Includes

// Begin Local Includes

#include <kprKAnalysisStepIntObj.h>

// Forward declarations

class kprCStaticStep;

// Class definition

class kprKStaticStepIntObj: public kprKAnalysisStepIntObj
{
  public:

    // Construct with mdb.model['name'].step['name'] context

    kprKStaticStepIntObj(
        const basNewModelShortcut&, const kprKStepShortcut&);
   ~kprKStaticStepIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetParameters(omuArguments&);

    // Member functions

    omuPrimitive* GetAdiabatic();
    omuPrimitive* GetTimePeriod();
    omuPrimitive* GetStabilizationMagnitude();
    omuPrimitive* GetStabilizationMethod();
    omuPrimitive* GetAdaptiveDampingRatio();
    omuPrimitive* GetContinueDampingFactors();
    omuPrimitive* GetTimeIncrementationMethod();
    omuPrimitive* GetMaxNumInc();
    omuPrimitive* GetInitialInc();
    omuPrimitive* GetMinInc();
    omuPrimitive* GetMaxInc();
    omuPrimitive* GetAmplitude();
    omuPrimitive* GetExtrapolation();
    omuPrimitive* GetNoStop();
    omuPrimitive* GetFullyPlastic();
    omuPrimitive* GetApplyContactIterations();
    omuPrimitive* GetContactSolutions();
    omuPrimitive* GetContactIterations();
    omuPrimitive* GetUseLongTermSolution();
    omuPrimitive* GetSolutionTechnique();
    omuPrimitive* GetReformKernel();

    static const char *TypeName();

  protected:

    const kprCStaticStep& ConstGetStaticStep() const;

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};


#endif  // #ifdef kprKStaticStepIntObj_h

