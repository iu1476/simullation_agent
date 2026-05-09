/* -*- mode: c++ -*- */
#ifndef klcKStepFragment_h
#define klcKStepFragment_h

///////////////////////////////////////////////////////////////////////////////
//
// Description:  Interface object for commands attached to the step.
//

// Begin local includes

#include <kprKStepFragment.h>

// Forward declarations

class klCLoadCase;
class omuArguments;

// Class definition

class klcKStepFragment : public kprKStepFragment
{
public:

    klcKStepFragment();
    virtual omuPrimitive* Copy() const;

    // Members

    omuPrimitive* GetLoadCases() const;
    omuPrimitive* LoadCase(omuArguments&);

    QString CommandPath(
        const QString&,
        const QString&,
        omuArguments&) const;

private:

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

#endif  // #ifdef klcKStepFragment_h