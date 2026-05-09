/*   -*- mode: c++ -*-   */
#ifndef kprCFlowStep_h
#define kprCFlowStep_h

// Includes


// Begin local includes
#include <BasicConstants.h>
#include <clsUid.h>
#include <kprCAnalysisStep.h>
#include <kprCTypeUtils.h>
#include <typTypeTag.h>


// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


// Class definition
class kprCFlowStep: public kprCAnalysisStep
{
  public:

    kprCFlowStep();
    virtual kprCStep* Copy() const;

    // Enums
    enum IncrementationEnm { FIXED_TIME, FIXED_CFL };
    enum WeightingFactorEnm { TRAPEZOID, GALERKIN, BACKWARD_EULER };
    enum SolverTypeEnm { FLEXIBLE, GENERALIZED };
    enum PressureTypeEnm { SSOR, AMG };
    enum PressureSolverEnm { CG, BCGS, FGMRES };
    enum SmootherTypeEnm { ICC, CHEBYCHEV };

    // Services

    virtual bool AllowLoadCases() const;
    virtual bool Explicit() const;
    virtual bool IsAdiabatic() const;
    virtual bool Nonmechanical() const;
    virtual bool Perturbation() const;
    virtual double TimePeriod() const;
    virtual NlgeomEnm Nlgeom() const;
    virtual ResponseEnm Response() const;
    virtual typTypeTag ProcedureType() const;
    virtual void AssertValid() const;
    int GetPresetLevel() const;

    virtual kprCEnergyEquationEnm EnergyEquation() const;
    virtual IncrementationEnm Incrementation() const;
    
    // Data members
    double timePeriod;
    kprCEnergyEquationEnm energyEquation;
    IncrementationEnm incrementation;
    double initialInc;
    double divergenceTol;
    double maximumCFL;
    int incAdjustmentFreq;
    double stepGrowthFactor;
    WeightingFactorEnm viscousFactor;
    WeightingFactorEnm boundaryFactor;

    bool momOutputDiagnostics;
    bool momOutputConvergence;
    int momIterationLimit;
    int momCheckingFreq;
    double momConvergenceLimit;

    PressureTypeEnm pressureType;
    bool pressOutputDiagnostics;
    bool pressOutputConvergence;
    int pressIterationLimit;
    int pressCheckingFreq;
    double pressConvergenceLimit;

    PressureSolverEnm pressSolverType;
    SmootherTypeEnm pressSmootherType;
    int pressPreSweeps;
    int pressPostSweeps;

    bool transOutputDiagnostics;
    bool transOutputConvergence;
    int transIterationLimit;
    int transCheckingFreq;
    double transConvergenceLimit;

    kprCTurbulenceModelEnm turbulenceModel;
    double turbPrandtlNumber;
    double turbCb1;
    double turbCb2;
    double turbCv1;
    double turbCv2;
    double turbCw1;
    double turbCw2;
    double turbCw3;
    double turbSigma;
    double turbKappa;

    double turbCmu;
    double turbCeps1;
    double turbCeps2t;
    double turbCeps3;
    double turbSigma_k;
    double turbSigma_eps;
    double turbSigma_rho;
    double turbBeta;
    double turbLambda0;

  private:

    clsUid m_ClsUid;

  public:

    // Static data members
    static inline double timePeriodDef();
    static inline kprCEnergyEquationEnm energyEquationDef();
    static inline IncrementationEnm incrementationDef();
    static inline double initialIncDef();
    static inline double divergenceTolDef();
    static inline double maximumCFLDef();
    static inline int incAdjustmentFreqDef();
    static inline double stepGrowthFactorDef();
    static inline WeightingFactorEnm viscousFactorDef();
    static inline WeightingFactorEnm boundaryFactorDef();
    static inline bool momOutputDiagnosticsDef();
    static inline bool momOutputConvergenceDef();
    static inline int momIterationLimitDef();
    static inline int momCheckingFreqDef();
    static inline double momConvergenceLimitDef();
    static inline PressureTypeEnm pressureTypeDef();
    static inline bool pressOutputDiagnosticsDef();
    static inline bool pressOutputConvergenceDef();
    static inline int pressIterationLimitDef();
    static inline int pressCheckingFreqDef();
    static inline double pressConvergenceLimitDef();
    static inline bool transOutputDiagnosticsDef();
    static inline bool transOutputConvergenceDef();
    static inline int transIterationLimitDef();
    static inline int transCheckingFreqDef();
    static inline double transConvergenceLimitDef();
    static inline kprCTurbulenceModelEnm turbulenceModelDef();
    static inline double turbPrandtlNumberDef();
    static inline double turbCb1Def();
    static inline double turbCb2Def();
    static inline double turbCv1Def();
    static inline double turbCv2Def();
    static inline double turbCw1Def();
    static inline double turbCw2Def();
    static inline double turbCw3Def();
    static inline double turbSigmaDef();
    static inline double turbKappaDef();
    static inline double turbCmuDef();
    static inline double turbCeps1Def();
    static inline double turbCeps2tDef();
    static inline double turbCeps3Def();
    static inline double turbSigma_kDef();
    static inline double turbSigma_epsDef();
    static inline double turbSigma_rhoDef();
    static inline double turbBetaDef();
    static inline double turbLambda0Def();
    static inline PressureSolverEnm pressSolverTypeDef();
    static inline SmootherTypeEnm pressSmootherTypeDef();
    static inline int pressPreSweepsDef();
    static inline int pressPostSweepsDef();

    static const char* constructorCmd();
    /* todo 
    static const char* flowStepCmd();
    static const char* timePeriodCmd();
    static const char* energyEquationCmd();
    static const char* incrementationCmd();
    static const char* initialIncCmd();
    static const char* divergenceTolCmd();
    static const char* maximumCFLCmd();
    static const char* incAdjustmentFreqCmd();
    static const char* stepGrowthFactorCmd();
    static const char* viscousFactorCmd();
    static const char* boundaryFactorCmd();
    static const char* momOutputDiagnosticsCmd();
    static const char* momOutputConvergenceCmd();
    static const char* momIterationLimitCmd();
    static const char* momCheckingFreqCmd();
    static const char* momConvergenceLimitCmd();
    static const char* pressureTypeCmd();
    static const char* pressOutputDiagnosticsCmd();
    static const char* pressOutputConvergenceCmd();
    static const char* pressIterationLimitCmd();
    static const char* pressCheckingFreqCmd();
    static const char* pressConvergenceLimitCmd();
    static const char* pressSolverTypeCmd();
    static const char* pressSmootherTypeCmd();
    static const char* pressPreSweepsCmd();
    static const char* pressPostSweepsCmd();
    static const char* transOutputDiagnosticsCmd();
    static const char* transOutputConvergenceCmd();
    static const char* transIterationLimitCmd();
    static const char* transCheckingFreqCmd();
    static const char* transConvergenceLimitCmd();
    static const char* turbulenceModelCmd();
    static const char* turbPrandtlNumberCmd();
    static const char* turbCb1Cmd();
    static const char* turbCb2Cmd();
    static const char* turbCv1Cmd();
    static const char* turbCv2Cmd();
    static const char* turbCw1Cmd();
    static const char* turbCw2Cmd();
    static const char* turbCw3Cmd();
    static const char* turbSigmaCmd();
    static const char* turbKappaCmd();
    static const char* turbCmuCmd();
    static const char* turbCeps1Cmd();
    static const char* turbCeps2tCmd();
    static const char* turbCeps3Cmd();
    static const char* turbSigma_kCmd();
    static const char* turbSigma_epsCmd();
    static const char* turbSigma_rhoCmd();
    static const char* turbBetaCmd();
    static const char* turbLambda0Cmd();
    */
    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Database interface
    kprCFlowStep(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
};


typedef omuPrimEnum<kprCFlowStep::IncrementationEnm,1> \
	    kprCFlowStepIncrementationConst;
typedef omuPrimEnum<kprCFlowStep::WeightingFactorEnm,1> \
	    kprCFlowStepWeightingConst;
typedef omuPrimEnum<kprCFlowStep::SolverTypeEnm,1> \
	    kprCFlowStepSolverTypeConst;
typedef omuPrimEnum<kprCFlowStep::PressureTypeEnm,1> \
	    kprCFlowStepPressureTypeConst;
typedef omuPrimEnum<kprCFlowStep::PressureSolverEnm,1> \
	    kprCFlowStepPressureSolverConst;
typedef omuPrimEnum<kprCFlowStep::SmootherTypeEnm,1> \
	    kprCFlowStepSmootherTypeConst;


inline double
kprCFlowStep::timePeriodDef()
{
    return 1.0;
}

inline kprCEnergyEquationEnm
kprCFlowStep::energyEquationDef()
{
    return ENERGY_NONE;
}

inline kprCFlowStep::IncrementationEnm
kprCFlowStep::incrementationDef()
{
    return kprCFlowStep::FIXED_CFL;
}

inline double
kprCFlowStep::initialIncDef()
{
    return 0.01;
}

inline double
kprCFlowStep::divergenceTolDef()
{
    return 1.0e-10;
}

inline double
kprCFlowStep::maximumCFLDef()
{
    return 0.45;
}

inline int
kprCFlowStep::incAdjustmentFreqDef()
{
    return 1;
}

inline double
kprCFlowStep::stepGrowthFactorDef()
{
    return 0.025;
}

inline kprCFlowStep::WeightingFactorEnm
kprCFlowStep::viscousFactorDef()
{
    return kprCFlowStep::TRAPEZOID;
}

inline kprCFlowStep::WeightingFactorEnm
kprCFlowStep::boundaryFactorDef()
{
    return kprCFlowStep::TRAPEZOID;
}

inline bool
kprCFlowStep::momOutputDiagnosticsDef()
{
    return false;
}

inline bool
kprCFlowStep::momOutputConvergenceDef()
{
    return false;
}

inline int
kprCFlowStep::momIterationLimitDef()
{
    return 50;
}

inline int
kprCFlowStep::momCheckingFreqDef()
{
    return 2;
}

inline double
kprCFlowStep::momConvergenceLimitDef()
{
    return 1.0e-5;
}

inline kprCFlowStep::PressureTypeEnm
kprCFlowStep::pressureTypeDef()
{
    return kprCFlowStep::AMG;
}

inline bool
kprCFlowStep::pressOutputDiagnosticsDef()
{
    return false;
}

inline bool
kprCFlowStep::pressOutputConvergenceDef()
{
    return false;
}

inline int
kprCFlowStep::pressIterationLimitDef()
{
    return 250;
}

inline int
kprCFlowStep::pressCheckingFreqDef()
{
    return 2;
}

inline double
kprCFlowStep::pressConvergenceLimitDef()
{
    return 1.0e-5;
}

inline kprCFlowStep::PressureSolverEnm
kprCFlowStep::pressSolverTypeDef()
{
    return kprCFlowStep::CG;
}

inline kprCFlowStep::SmootherTypeEnm
kprCFlowStep::pressSmootherTypeDef()
{
    return kprCFlowStep::ICC;
}

inline int
kprCFlowStep::pressPreSweepsDef()
{
    return 1;
}

inline int
kprCFlowStep::pressPostSweepsDef()
{
    return 1;
}

inline bool
kprCFlowStep::transOutputDiagnosticsDef()
{
    return false;
}

inline bool
kprCFlowStep::transOutputConvergenceDef()
{
    return false;
}

inline int
kprCFlowStep::transIterationLimitDef()
{
    return 50;
}

inline int
kprCFlowStep::transCheckingFreqDef()
{
    return 2;
}

inline double
kprCFlowStep::transConvergenceLimitDef()
{
    return 1.0e-5;
}

inline kprCTurbulenceModelEnm
kprCFlowStep::turbulenceModelDef()
{
    return TURB_NONE;
}

inline double
kprCFlowStep::turbPrandtlNumberDef()
{
    return 0.8889;
}

inline double
kprCFlowStep::turbCb1Def()
{
    return 0.1355;
}

inline double
kprCFlowStep::turbCb2Def()
{
    return 0.622;
}

inline double
kprCFlowStep::turbCv1Def()
{
    return 7.1;
}

inline double
kprCFlowStep::turbCv2Def()
{
    return 5.0;
}

inline double
kprCFlowStep::turbCw1Def()
{
    return 3.2391;
}

inline double
kprCFlowStep::turbCw2Def()
{
    return 0.3;
}

inline double
kprCFlowStep::turbCw3Def()
{
    return 2.0;
}

inline double
kprCFlowStep::turbSigmaDef()
{
    return 0.6667;
}

inline double
kprCFlowStep::turbKappaDef()
{
    return 0.41;
}

inline double
kprCFlowStep::turbCmuDef()
{
    return 0.085;
}

inline double
kprCFlowStep::turbCeps1Def()
{
    return 1.42;
}

inline double
kprCFlowStep::turbCeps2tDef()
{
    return 1.68;
}

inline double
kprCFlowStep::turbCeps3Def()
{
    return -0.6336;
}

inline double
kprCFlowStep::turbSigma_kDef()
{
    return 0.72;
}

inline double
kprCFlowStep::turbSigma_epsDef()
{
    return 0.72;
}

inline double
kprCFlowStep::turbSigma_rhoDef()
{
    return 0.85;
}

inline double
kprCFlowStep::turbBetaDef()
{
    return 0.012;
}

inline double
kprCFlowStep::turbLambda0Def()
{
    return 4.38;
}

#endif
