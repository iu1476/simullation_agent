/* -*- mode: c++ -*- */
#ifndef kprKResponseSpectrumIntObj_h
#define kprKResponseSpectrumIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kprKResponseSpectrumStepIntObj.h
//
// Description:  Response SpectrumStep interface object.
//

// Includes

// Begin Local Includes

#include <kprKAnalysisStepIntObj.h>
#include <kprCResponseSpectrumStep.h>

// Forward declarations 

// Shortcuts


// Class definition

class kprKResponseSpectrumStepIntObj: public kprKAnalysisStepIntObj
{
  public:

    kprKResponseSpectrumStepIntObj(
        const basNewModelShortcut&, const kprKStepShortcut&);
   ~kprKResponseSpectrumStepIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetParameters(omuArguments&);

    // Member functions

    omuPrimitive* GetComp();
    omuPrimitive* GetSummation();
    omuPrimitive* GetComponents();

    omuPrimitive* GetDirectDamping();

    static const char* TypeName();
  protected:

    const kprCResponseSpectrumStep& ConstGetResponseSpectrumStep() const;

    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[5];
};

#endif  // #ifdef kprKResponseSpectrumStepIntObj_h
