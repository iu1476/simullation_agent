/* -*- mode: c++ -*- */
#ifndef kbcKStepFragment_h
#define kbcKStepFragment_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kbcKStepFragment.h
// 
// Description:  Interface object for boundary condition state commands attached 
//               to the step.
//

// Begin local includes

#include <kprKStepFragment.h>

// Forward declarations

// Class definition

class kbcKStepFragment: public kprKStepFragment
{
  public:

    kbcKStepFragment();
    virtual  omuPrimitive* Copy() const;

    omuPrimitive* GetBCStates() const;

  private:

    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[2];
};

#endif  // #ifdef kbcKStepFragment_h
