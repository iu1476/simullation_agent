/*   -*- mode: c++ -*-   */
#ifndef kprCFrequencyStep_h
#define kprCFrequencyStep_h

// Includes

// Begin local includes
#include <BasicConstants.h>

#include <kprCAnalysisStep.h>
#include <typTypeTag.h>

#include <clsUid.h>
#include <clsxp1DArrayListString.h>
#include <clsxp1DArrayListDouble.h>
#include <clsxp1DArrayListInt.h>

#ifdef SAM_FOR_GCH
#include <climits>
#endif

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Class definition

class kprCFrequencyStep : public kprCAnalysisStep
{
public:

    kprCFrequencyStep();
    virtual kprCStep* Copy() const;

    // Enum
    enum NormalizationEnm { DISPLACEMENT, MASS };
    enum AllEigenEnm { ALL };
    enum AcousticEnm { AC_OFF, AC_ON, AC_PROJECTION };

    // Services

    virtual bool AllowLoadCases() const;
    virtual bool Perturbation() const;
    virtual typTypeTag ProcedureType() const;
    virtual bool Explicit() const;
    virtual double TimePeriod() const;
    virtual NlgeomEnm Nlgeom() const;
    virtual void AssertValid() const;               // Consistency checking
    virtual bool Nonmechanical() const;
    virtual bool IsAdiabatic() const;
    virtual kprCStep::ResponseEnm Response() const;

    // Data members

    int numEigen;
    double maxEigen;
    double shift;
    int vectors;
    int maxIterations;
    EigensolverEnm eigensolver;
    bool projectDamping;
    double minEigen;
    int blockSize;
    int maxBlocks;
    double timePeriod;
    NormalizationEnm normalization;
    double propertyEvaluationFrequency;
    AcousticEnm acousticCoupling;
    bool residualModes;
    bool simLinearDynamics;
    double substructureCutoffMultiplier; // AMSparam1
    double firstCutoffMultiplier; // AMSparam2
    double secondCutoffMultiplier; // AMSparam3
    double acousticRangeFactor;

    /*
    clsxp1DArrayListString residualModeRegion;
    clsxp1DArrayListInt residualModeDof;
    rgnCRegion limitSavedEigenvectorRegion;
    */

    clsUid m_ClsUid;
    // Static data members

    static inline int maxIterationsDef();
    static inline double shiftDef();
    static inline int numEigenDef();
    static inline double maxEigenDef();
    static inline EigensolverEnm eigensolverDef();
    static inline bool projectDampingDef();
    static inline double minEigenDef();
    static inline int blockSizeDef();
    static inline int maxBlocksDef();
    static inline double timePeriodDef();
    static inline NormalizationEnm normalizationDef();
    static inline double propertyEvaluationFrequencyDef();
    static inline AcousticEnm acousticCouplingDef();
    static inline bool residualModesDef();
    static inline bool simLinearDynamicsDef();
    static inline double substructureCutoffMultiplierDef();
    static inline double secondCutoffMultiplierDef();
    static inline double firstCutoffMultiplierDef();
    static inline double acousticRangeFactorDef();

    static const char* constructorCmd();
    static const char* frequencyCmd();
    static const char* numEigenCmd();
    static const char* maxEigenCmd();
    static const char* shiftCmd();
    static const char* vectorsCmd();
    static const char* maxIterationsCmd();
    static const char* eigensolverCmd();
    static const char* projectDampingCmd();
    static const char* minEigenCmd();
    static const char* blockSizeCmd();
    static const char* maxBlocksCmd();
    static const char* normalizationCmd();
    static const char* propertyEvaluationFrequencyCmd();
    static const char* acousticCouplingCmd();
    static const char* residualModesCmd();
    static const char* simLinearDynamicsCmd();
    static const char* limitSavedEigenvectorRegionCmd();
    static const char* residualModeRegionCmd();
    static const char* residualModeDofCmd();
    static const char* substructureCutoffMultiplierCmd();
    static const char* secondCutoffMultiplierCmd();
    static const char* firstCutoffMultiplierCmd();
    static const char* acousticRangeFactorCmd();

    // Static member functions

    static int VectorsDef(int numberEigenvalues);


	virtual typTypeTag DynTypeId() const;
	static typTypeTag TypeId();

public: // Database interface
    kprCFrequencyStep(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
};

typedef omuPrimEnum<kprCFrequencyStep::NormalizationEnm, 1> kprCFrequencyStepNormalizationConst;
typedef omuPrimEnum<kprCFrequencyStep::AllEigenEnm, 1> kprCFrequencyStepAllEigenConst;
typedef omuPrimEnum<kprCFrequencyStep::AcousticEnm, 1> kprCFrequencyStepAcousticConst;

inline double kprCFrequencyStep::substructureCutoffMultiplierDef()
{
    return 5.;
}
inline double kprCFrequencyStep::firstCutoffMultiplierDef()
{
    return 1.7;
}
inline double kprCFrequencyStep::secondCutoffMultiplierDef()
{
    return 1.1;
}
inline int kprCFrequencyStep::maxIterationsDef()
{
    return 30;
}
inline double kprCFrequencyStep::shiftDef()
{
    return DBL_MAX;
}
inline int kprCFrequencyStep::numEigenDef()
{
    return INT_MAX;
}
inline double kprCFrequencyStep::maxEigenDef()
{
    return DBL_MAX;
}
inline kprCStep::EigensolverEnm kprCFrequencyStep::eigensolverDef()
{
    return kprCStep::LANCZOS;
}
inline bool kprCFrequencyStep::projectDampingDef() {
    return true;
}
inline double kprCFrequencyStep::minEigenDef()
{
    return DBL_MAX;
}
inline int kprCFrequencyStep::blockSizeDef()
{
    return INT_MAX;
}
inline int kprCFrequencyStep::maxBlocksDef()
{
    return INT_MAX;
}
inline double kprCFrequencyStep::timePeriodDef()
{
    return 0.0;
}
inline kprCFrequencyStep::NormalizationEnm kprCFrequencyStep::normalizationDef()
{
    return kprCFrequencyStep::DISPLACEMENT;
}
inline double kprCFrequencyStep::propertyEvaluationFrequencyDef()
{
    return DBL_MAX;   // implies omission
}
inline kprCFrequencyStep::AcousticEnm kprCFrequencyStep::acousticCouplingDef()
{
    return kprCFrequencyStep::AC_ON;
}
inline bool kprCFrequencyStep::residualModesDef()
{
    return false;
}
inline bool kprCFrequencyStep::simLinearDynamicsDef()
{
    return false;
}
inline double kprCFrequencyStep::acousticRangeFactorDef()
{
    return 1.0;
}

#endif /* kprC_FrequencyStep_h */