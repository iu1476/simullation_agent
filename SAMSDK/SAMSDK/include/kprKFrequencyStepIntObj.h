/* -*- mode: c++ -*- */
#ifndef kprKFrequencyStepIntObj_h
#define kprKFrequencyStepIntObj_h

// Includes

// Begin Local Includes

#include <kprKAnalysisStepIntObj.h>

// Forward declarations 

class kprCFrequencyStep;

// Class definition

class kprKFrequencyStepIntObj : public kprKAnalysisStepIntObj
{
public:

    // Construct with mdb.model['name'].step['name'] context

    kprKFrequencyStepIntObj(const basNewModelShortcut&, const kprKStepShortcut&);
    ~kprKFrequencyStepIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetParameters(omuArguments& args);

    // member functions

    omuPrimitive* GetNumEigen();
    omuPrimitive* GetMaxEigen();
    omuPrimitive* GetShift();
    omuPrimitive* GetVectors();
    omuPrimitive* GetMaxIterations();
    omuPrimitive* GetEigensolver();
    omuPrimitive* GetMaxBlocks();
    omuPrimitive* GetBlockSize();
    omuPrimitive* GetMinEigen();
    omuPrimitive* GetAcousticCoupling();
    omuPrimitive* GetNormalization();
    omuPrimitive* GetProjectDamping();
    omuPrimitive* GetPropertyEvaluationFrequency();
    omuPrimitive* GetResidualModes();
    omuPrimitive* GetSimLinearDynamics();
    omuPrimitive* GetSubstructureCutoffMultiplier();
    omuPrimitive* GetFirstCutoffMultiplier();
    omuPrimitive* GetSecondCutoffMultiplier();
    omuPrimitive* GetLimitSavedEigenvectorRegion();
    omuPrimitive* GetResidualModeRegion();
    omuPrimitive* GetResidualModeDof();
    omuPrimitive* GetAcousticRangeFactor();

    static const char* TypeName();

private:

    const kprCFrequencyStep& ConstGetFrequencyStep() const;

    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[23];
};
#endif  // #ifdef kprK_FrequencyStepIntObj_h