/* -*- mode: c++ -*- */
#ifndef kprKDynamicDAAStepIntObj_h
#define kprKDynamicDAAStepIntObj_h

// Includes

// Begin Local Includes

#include <kprKAnalysisStepIntObj.h>

// Forward declarations 

class kprCDynamicDAAStep;

// Class definition

class kprKDynamicDAAStepIntObj : public kprKAnalysisStepIntObj
{
public:

    // Construct with mdb.model['name'].step['name'] context

    kprKDynamicDAAStepIntObj(const basNewModelShortcut&, const kprKStepShortcut&);
    ~kprKDynamicDAAStepIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetParameters(omuArguments& args);

    // member functions

    omuPrimitive* GetFluidSpeed();
    omuPrimitive* GetFluidDensity();
    omuPrimitive* GetFluidDamping();
    omuPrimitive* GetAlfa();
    omuPrimitive* GetBeta();
    omuPrimitive* GetStepSize();
    omuPrimitive* GetTotalSteps();
    omuPrimitive* GetStepSizeCoefficient();
    omuPrimitive* GetVariableStepInterval();
    omuPrimitive* GetHistoryOutputControl();
    omuPrimitive* GetDaaParallel();

    static const char* TypeName();

private:

    const kprCDynamicDAAStep& ConstGetFrequencyStep() const;

    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[23];
};
#endif  // #ifdef kprK_FrequencyStepIntObj_h