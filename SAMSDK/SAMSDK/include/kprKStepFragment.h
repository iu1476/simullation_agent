/* -*- mode: c++ -*- */
#ifndef kprKStepFragment_h
#define kprKStepFragment_h

// Begin local includes

#include <omuFragment.h>
#include <cowList.h>
#include <cowArrayCOW.h>
#include <basNewModelShortcut.h>
#include <kprKStepShortcut.h>
#include <kprKStepIntObj.h>

// Forward declarations
class kprKStepIntObj;
class kprKStepContainer;


// Class definition

class kprKStepFragment : public omuFragment<kprKStepIntObj>
{
public:

    virtual ~kprKStepFragment();

    omuPrimitive* Copy() const;

    const omuShortcut& BaseShortcut() const { return stepShortcut; }
    basNewModelShortcut modelShortcut;
    kprKStepShortcut stepShortcut;
};

COWARRAYCOW2_DECL(kprKStepFragment, cowVirtual);
COWLIST_ITER_DECL(kprKStepFragmentCOW, kprKListStepFragment);

#endif  // #ifdef kprK_StepFragment_h
