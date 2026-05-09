/* -*- mode: c++ -*- */
#ifndef kprKInitialStepIntObj_h
#define kprKInitialStepIntObj_h
// Includes

// Begin Local Includes

#include <kprKStepIntObj.h>

// Forward declarations 

class kprKInitialStep;

// Class definition

class kprKInitialStepIntObj : public kprKStepIntObj
{
public:

    kprKInitialStepIntObj(const basNewModelShortcut&, const kprKStepShortcut&);
    ~kprKInitialStepIntObj();

    virtual omuPrimitive* Copy() const;

    static const char* TypeName();

    // Methods

    omuPrimitive* SetParameters(omuArguments&);
};

#endif  // #ifdef kprK_InitialStepIntObj_h
