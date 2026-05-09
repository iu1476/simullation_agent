/* -*- mode: c++ -*- */
#ifndef kpfKStepFragment_h
#define kpfKStepFragment_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kpfKStepFragment.h
// 
// Description:  Interface object for load commands attached to the step.
//

// Begin local includes

#include <kprKStepFragment.h>

// Forward declarations

// Class definition

class kpfKStepFragment: public kprKStepFragment
{
public:
    kpfKStepFragment();
    virtual omuPrimitive* Copy() const;

    // Members

    omuPrimitive* GetFieldStates() const;

private:
    
    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

#endif  // #ifdef kpfKStepFragment_h
