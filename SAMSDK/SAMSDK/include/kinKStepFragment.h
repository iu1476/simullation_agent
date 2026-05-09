/* -*- mode: c++ -*- */
#ifndef kinKStepFragment_h
#define kinKStepFragment_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kinKStepFragment.h
// 
// Description:  Interface object for interaction cmds attached to the step.
//

// Begin local includes

#include <kprKStepFragment.h>

// Forward declarations

class kinC_Interaction;

// Class definition

class kinKStepFragment: public kprKStepFragment
{
  public:

    kinKStepFragment();
    virtual ~kinKStepFragment();
    virtual omuPrimitive* Copy() const;

    // Members

    omuPrimitive* GetInteractionStates();

  private:
    
    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

#endif  // #ifdef kinKStepFragment_h
