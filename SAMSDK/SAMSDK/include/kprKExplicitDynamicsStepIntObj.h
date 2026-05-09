/* -*- mode: c++ -*- */
#ifndef kprKExplicitDynamicsStepIntObj_h
#define kprKExplicitDynamicsStepIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kprKExplicitDynamicsStepIntObj.h
//
// Description:  Explicit DynamicsStep interface object.
//

// Includes

// Begin Local Includes

#include <kprKAnalysisStepIntObj.h>
#include <kprCExplicitDynamicsStep.h>

// Forward declarations 
class omuPrimTuple;

// Shortcuts

// basMEMBER_SHORTCUT_DECL(kprKStep, kprCArrayMassScaling, kprKArrayMassScalingInExplicitShortcut);

// Class definition

class kprKExplicitDynamicsStepIntObj: public kprKAnalysisStepIntObj
{
  public:

    kprKExplicitDynamicsStepIntObj(
        const basNewModelShortcut&, const kprKStepShortcut&);
   ~kprKExplicitDynamicsStepIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetParameters(omuArguments&);

    // member functions

    omuPrimitive* GetTimeIncrementationMethod();
    omuPrimitive* GetAdiabatic();
    omuPrimitive* GetTimePeriod();
    omuPrimitive* GetUserDefinedInc();
    omuPrimitive* GetMaxIncrement();
    omuPrimitive* GetScaleFactor();
    omuPrimitive* GetLinearBulkViscosity();
    omuPrimitive* GetQuadBulkViscosity();
    omuPrimitive* GetMassScaling();

    static const char* TypeName();
  protected:

    const kprCExplicitDynamicsStep& ConstGetExplicitDynamicsStep() const;

    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[10];
};

#endif  // #ifdef kprKExplicitDynamicsStepIntObj_h
