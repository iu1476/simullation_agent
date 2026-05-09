/* -*- mode: c++ -*- */
#ifndef kprKStaticLinearPerturbationStepIntObj_h
#define kprKStaticLinearPerturbationStepIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kprKStaticLinearPerturbationStepIntObj.h
//
// Description:  StaticLinearPerturbationStep interface object.
//

// Includes

// Begin Local Includes

#include <kprKAnalysisStepIntObj.h>

// Forward declarations 

class kprCStaticLinearPerturbationStep;

// Class definition

class kprKStaticLinearPerturbationStepIntObj : public kprKAnalysisStepIntObj
{
public:

    // Construct with mdb.model['name'].step['name'] context

    kprKStaticLinearPerturbationStepIntObj(
        const basNewModelShortcut&, const kprKStepShortcut&);
    ~kprKStaticLinearPerturbationStepIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetParameters(omuArguments&);

    static const char* TypeName();

protected:

    const kprCStaticLinearPerturbationStep& ConstGetStaticLinearPerturbationStep() const;

    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[1];
};


#endif  // #ifdef kprKStaticLinearPerturbationStepIntObj_h