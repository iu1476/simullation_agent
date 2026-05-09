/*   -*- mode: c++ -*-   */
#ifndef kprCStep_h
#define kprCStep_h

// Begin local includes
#include <clsIntCOW.h>
#include <clsUid.h>
#include <cowArrayCOW.h>
#include <QString>
#include <omuPrimEnum.h>
#include <typTypeTag.h>

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
// Base class step

class kprCStep
{
public:

    kprCStep();
    virtual ~kprCStep();

    // Enums
    enum ResponseEnm { STEADY_STATE, TRANSIENT, NOT_APPLICABLE };
    enum NlgeomEnm { OFF, ON, NOT_AVAILABLE, ALWAYS_OFF };
    enum AmplitudeEnm { STEP, RAMP };
    enum ExtrapolationEnm { LINEAR, PARABOLIC, NONE, VELOCITY_PARABOLIC, EXTRAPOLATION_DEFAULT };
    enum DefaultEnm { DEFAULT };
    enum EigensolverEnm { SUBSPACE, LANCZOS, AMS };
    enum SolutionTechniqueEnm { FULL_NEWTON, SEPARATED, CONTACT_ITERATIONS, QUASI_NEWTON };
    enum TimeIncrementationMethodEnm { AUTOMATIC, FIXED };
    enum MatrixSolverEnm {
        DIRECT, ITERATIVE,
        DDM_ITERATIVE_DEPR,      // obsolete value from 6.9-1
        DIRECT_SYMMETRIC_DEPR,   // obsolete value from 6.9-1
        DIRECT_UNSYMMETRIC_DEPR, // obsolete value from 6.9-1
        SOLVER_DEFAULT_DEPR
    };   // obsolete value from 6.9-1
    enum MatrixStorageEnm { SOLVER_DEFAULT, SYMMETRIC, UNSYMMETRIC };
    enum ConvertSDIEnm { CONVERT_SDI_OFF, CONVERT_SDI_ON, CONVERT_SDI_PROPAGATED };

    // Virtual methods

    virtual kprCStep* Copy() const = 0;
    virtual bool IsAdiabatic() const = 0;
    virtual bool AllowLoadCases() const = 0;
    virtual bool AllowAdaptiveMeshDomains() const = 0;
    virtual uint ProcedureType() const = 0;
    virtual bool Nonmechanical() const = 0;
    virtual bool Explicit() const = 0;
    virtual ResponseEnm Response() const = 0;
    virtual double TimePeriod() const = 0;
    virtual NlgeomEnm Nlgeom() const = 0;
    virtual bool Perturbation() const = 0;
    virtual void AssertValid() const = 0;               // Consistency checking
    virtual bool Flow() const;
    virtual bool SimBased() const;

    static bool Perturbation(uint);
    static double TypicalMinimumDef(double, double);
    static double TimePeriodBasedMinimumDef(double);
    static inline int reformKernelDef();

    // Methods
    virtual void Suppress() = 0;
    virtual void Resume() = 0;

    bool IsSuppressed() const { return suppress; }

    // Data member

    enum StepTypeEnm { INITIAL, ANALYSIS };

    QString solverInput;
    QString description;
    bool       suppress;
    int        stepId;

    // Messaging/database interface

	virtual typTypeTag DynTypeId() const;
	static typTypeTag TypeId();
    static const char* nameCmd();
    static const char* stepCmd();
    static const char* stepRepositoryCmd();
    static const char* copyCmd();
    static const char* setParametersCmd();
    static const char* solverInputCmd();
    static const char* boundaryConditionCmd();
    static const char* descriptionCmd();
    static const char* generalStepsCmd();
    static const char* perturbationStepsCmd();
    static const char* generalReplacementStepsCmd();
    static const char* perturbationReplacementStepsCmd();
    static const char* initialCmd();
    static const char* maintainAttributesCmd();
    static const char* procedureTypeCmd();
    static const char* allowAdaptiveMeshDomainsCmd();
    static const char* suppressedCmd();
    static const char* suppressCmd();
    static const char* resumeCmd();

    static const char* NLGEOM_ON();
    static const char* NLGEOM_OFF();
    static const char* NLGEOM_NA();

    kprCStep(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(kprCStep, cowVirtual);

typedef omuPrimEnum<kprCStep::AmplitudeEnm, 1> kprCAmplitudeConst;
typedef omuPrimEnum<kprCStep::ExtrapolationEnm, 1> kprCExtrapolationConst;
typedef omuPrimEnum<kprCStep::MatrixSolverEnm, 1> kprCMatrixSolverConst;
typedef omuPrimEnum<kprCStep::MatrixStorageEnm, 1> kprCMatrixStorageConst;
typedef omuPrimEnum<kprCStep::ConvertSDIEnm, 1> kprCConvertSDIConst;
typedef omuPrimEnum<kprCStep::DefaultEnm, 1> kprCDefaultConst;
typedef omuPrimEnum<kprCStep::EigensolverEnm, 1> kprCEigensolverConst;
typedef omuPrimEnum<kprCStep::SolutionTechniqueEnm, 1> kprCSolutionTechniqueConst;
typedef omuPrimEnum<kprCStep::NlgeomEnm, 1> kprCNlgeomConst;
typedef omuPrimEnum<kprCStep::ResponseEnm, 1> kprCResponseConst;
typedef omuPrimEnum<kprCStep::TimeIncrementationMethodEnm, 1> kprCIncrementationConst;
typedef omuPrimEnum<uint, 602> kprCProcedureTypeConst;

inline int kprCStep::reformKernelDef() {
    return 8;
}

#endif /* kprCStep_h */