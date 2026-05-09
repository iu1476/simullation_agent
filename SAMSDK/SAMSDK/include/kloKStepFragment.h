/* -*- mode: c++ -*- */
#ifndef kloKStepFragment_h
#define kloKStepFragment_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kloKStepFragment.h
// 
// Description:  Interface object for load commands attached to the step.
//

// Begin local includes

#include <kprKStepFragment.h>

// Forward declarations

// Class definition

class kloKStepFragment : public kprKStepFragment
{
public:

    kloKStepFragment();
    virtual omuPrimitive* Copy() const;

    // Members

    omuPrimitive* GetLoadStates() const;

private:

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

#endif  // #ifdef kloKStepFragment_h