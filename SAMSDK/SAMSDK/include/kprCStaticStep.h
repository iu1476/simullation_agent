/*   -*- mode: c++ -*-   */
#ifndef kprCStaticStep_h
#define kprCStaticStep_h


// Includes

// Begin local includes
#include <BasicConstants.h>

#include <kprCAnalysisStep.h>

#include <typTypeTag.h>

#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Class definition

class kprCStaticStep : public kprCAnalysisStep
{
public:

    kprCStaticStep();
    virtual kprCStep* Copy() const;

    // Enum
    enum StabilizationEnm 
    {
        NONE,
        DISSIPATED_ENERGY_FRACTION,
        DAMPING_FACTOR
    };

    // Services

    virtual bool AllowAdaptiveMeshDomains() const;
    virtual bool AllowLoadCases() const;
    virtual bool Perturbation() const;
    virtual typTypeTag ProcedureType() const;
    virtual bool Nonmechanical() const;
    virtual bool Explicit() const;
    virtual ResponseEnm Response() const;
    virtual kprCStep::SolutionTechniqueEnm SolutionTechnique() const;
    virtual double TimePeriod() const;
    virtual StabilizationEnm StabilizationMethod() const;
    virtual double StabilizationMagnitude() const;
    virtual NlgeomEnm Nlgeom() const;
    virtual void AssertValid() const;               // Consistency checking
    virtual bool IsAdiabatic() const;

    // Data members

    NlgeomEnm nlgeom;
    bool adiabatic;
    double timePeriod;
    StabilizationEnm stabilizationMethod;
    double stabilizationMagnitude;
    TimeIncrementationMethodEnm timeIncrementationMethod;
    int maxNumInc;
    double initialInc;
    double minInc;
    double maxInc;
    AmplitudeEnm amplitude;
    ExtrapolationEnm extrapolation;
    bool noStop;
    QString fullyPlastic;
    double contactSolutions;
    int contactIterations;
    bool applyContactIterations, useLongTermSolution;
    SolutionTechniqueEnm solutionTechnique;
    int reformKernel;
    bool continueDampingFactors;
    double adaptiveDampingRatio;
    clsUid m_ClsUid;

    // StaticStep data members

    static inline bool adiabaticDef();
    static inline double timePeriodDef();
    static inline StabilizationEnm stabilizationMethodDef();
    static inline double stabilizationMagnitudeDef();
    static inline double stabilizationMagnitudeUseDef();
    static inline TimeIncrementationMethodEnm timeIncrementationMethodDef();
    static inline int maxNumIncDef();
    static inline AmplitudeEnm amplitudeDef();
    static inline ExtrapolationEnm extrapolationDef();
    static inline bool noStopDef();
    static inline SolutionTechniqueEnm solutionTechniqueDef();
    static inline bool continueDampingFactorsDef();
    static inline double adaptiveDampingRatioDef();
    static inline double adaptiveDampingRatioTypicalValue();
    static inline double contactSolutionsDef();
    static inline int contactIterationsDef();

    static const char* constructorCmd();
    static const char* staticCmd();
    static const char* adiabaticCmd();
    static const char* timePeriodCmd();
    static const char* stabilizationCmd();
    static const char* stabilizationMagnitudeCmd();
    static const char* stabilizationMethodCmd();
    static const char* timeIncrementationMethodCmd();
    static const char* maxNumIncCmd();
    static const char* initialIncCmd();
    static const char* minIncCmd();
    static const char* maxIncCmd();
    static const char* amplitudeCmd();
    static const char* extrapolationCmd();
    static const char* noStopCmd();
    static const char* fullyPlasticCmd();
    static const char* contactSolutionsCmd();
    static const char* contactIterationsCmd();
    static const char* applyContactIterationsCmd();
    static const char* useLongTermSolutionCmd();
    static const char* solutionTechniqueCmd();
    static const char* reformKernelCmd();
    static const char* continueDampingFactorsCmd();
    static const char* adaptiveDampingRatioCmd();

    static double MinimumDef(double, double);

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public: // Database interface
    kprCStaticStep(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;


};

typedef omuPrimEnum<kprCStaticStep::StabilizationEnm, 1> kprCStaticStepStabilizationMethodConst;


// instantiators for class kprCStaticStep
inline kprCStaticStep::StabilizationEnm kprCStaticStep::stabilizationMethodDef() {
    return kprCStaticStep::NONE;
}
inline bool kprCStaticStep::adiabaticDef() {
    return false;
}
inline double kprCStaticStep::timePeriodDef() {
    return 1.0;
}
inline double kprCStaticStep::stabilizationMagnitudeDef() {
    return DBL_MAX;
}
inline double kprCStaticStep::stabilizationMagnitudeUseDef() {
    return 0.0002;
}
inline kprCStep::TimeIncrementationMethodEnm kprCStaticStep::timeIncrementationMethodDef() {
    return kprCStep::AUTOMATIC;
}
inline int kprCStaticStep::maxNumIncDef() {
    return 100;
}
inline kprCStep::AmplitudeEnm kprCStaticStep::amplitudeDef() {
    return kprCStep::RAMP;
}
inline kprCStep::ExtrapolationEnm kprCStaticStep::extrapolationDef() {
    return kprCStep::LINEAR;
}
inline bool kprCStaticStep::noStopDef() {
    return false;
}
inline kprCStaticStep::SolutionTechniqueEnm kprCStaticStep::solutionTechniqueDef() {
    return kprCStep::FULL_NEWTON;
}
inline bool kprCStaticStep::continueDampingFactorsDef() {
    return false;
}
inline double kprCStaticStep::adaptiveDampingRatioDef() {
    return DBL_MAX;
}
inline double kprCStaticStep::adaptiveDampingRatioTypicalValue() {
    return 0.05;
}
inline double kprCStaticStep::contactSolutionsDef() {
    return 1.0;
}
inline int kprCStaticStep::contactIterationsDef() {
    return 30;
}
#endif /* kprCStaticStep_h */
