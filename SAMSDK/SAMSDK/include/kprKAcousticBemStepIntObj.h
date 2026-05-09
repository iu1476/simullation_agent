/* -*- mode: c++ -*- */
#ifndef kprKAcousticBemStepIntObj_h
#define kprKAcousticBemStepIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kprKAcousticBemStepIntObj_h.h
//

//

// Includes

// Begin Local Includes

#include <kprKAnalysisStepIntObj.h>
#include <kprCAcousticBemStep.h>

// Forward declarations 


// Class definition

class kprKAcousticBemStepIntObj: public kprKAnalysisStepIntObj
{
  public:

    // Construct with mdb.model['name'].step['name'] context

    kprKAcousticBemStepIntObj(
        const basNewModelShortcut&, const kprKStepShortcut&);
   ~kprKAcousticBemStepIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetParameters(omuArguments&);

    // Member functions

    omuPrimitive* GetFrequencyRange();
	omuPrimitive* GetRegion() const;
    omuPrimitive* GetProblem() const;
	omuPrimitive* GetSolver() const;
	omuPrimitive* GetMaxl() const;
	omuPrimitive* GetLevmx() const;
	omuPrimitive* GetNexp() const;
	omuPrimitive* GetNtylr() const;
	omuPrimitive* GetTolerance() const;


    
    static const char* TypeName();
  protected:

    const kprCAcousticBemStep& ConstGetSteadyStateDirectStep() const;

    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[12];
};

#endif  // #ifdef kprKAcousticBemStepIntObj_h



