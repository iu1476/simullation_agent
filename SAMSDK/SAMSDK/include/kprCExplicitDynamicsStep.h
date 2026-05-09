/*   -*- mode: c++ -*-   */
#ifndef kprCExplicitDynamicsStep_h
#define kprCExplicitDynamicsStep_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kprCExplicitDynamicsStep.h
//
// Description:  Explicit DynamicsStep procedure class definition.
//
// Includes

// Begin local includes
#include <BasicConstants.h>

#include <kprCAnalysisStep.h>
#include <kprCMassScaling.h>
#include <typTypeTag.h>

#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Explicit class definition

class kprCExplicitDynamicsStep: public kprCAnalysisStep
{
public:

    kprCExplicitDynamicsStep();
    virtual kprCStep* Copy() const;

    // Enum

    enum TimeIncrementationMethodEnm
    {
        AUTOMATIC_GLOBAL,
        FIXED_USER_DEFINED_INC,
        AUTOMATIC_EBE,
        FIXED_EBE
    };

    // Services

    virtual bool AllowAdaptiveMeshDomains() const;
    virtual bool AllowLoadCases() const;
    virtual bool Perturbation() const;
    virtual typTypeTag ProcedureType() const;
    virtual bool Nonmechanical() const;
    virtual bool Explicit() const;
    virtual ResponseEnm Response() const;
    virtual double TimePeriod() const;
    virtual NlgeomEnm Nlgeom() const;
    virtual void AssertValid() const;               // Consistency checking
    virtual bool IsAdiabatic() const { return adiabatic; };

    // Data members

    NlgeomEnm nlgeom;
    TimeIncrementationMethodEnm timeIncrementationMethod;
    bool adiabatic;
    double timePeriod;
    double userDefinedInc;
    double maxIncrement;
    double scaleFactor;
    double linearBulkViscosity;
    double quadBulkViscosity;

    kprCMassScalingList massScaling;

    clsUid m_ClsUid;

    // Static data members

    static inline bool adiabaticDef();
    static inline double timePeriodDef();
    static inline TimeIncrementationMethodEnm timeIncrementationMethodDef();
    static inline double scaleFactorDef();
    static inline double linearBulkViscosityDef();
    static inline double quadBulkViscosityDef();
    static inline double userDefinedIncDef();
    static inline double maxIncrementDef();

    static const char* constructorCmd();
    static const char* explicitDynamicsStepCmd();
    static const char* adiabaticCmd();
    static const char* timePeriodCmd();
    static const char* timeIncrementationMethodCmd();
    static const char* userDefinedIncCmd();
    static const char* maxIncrementCmd();
    static const char* scaleFactorCmd();
    static const char* linearBulkViscosityCmd();
    static const char* quadBulkViscosityCmd();

    static const char* massScalingCmd();

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public: // Database interface
    kprCExplicitDynamicsStep(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
};

typedef omuPrimEnum<kprCExplicitDynamicsStep::TimeIncrementationMethodEnm,1> kprCExplicitDynamicsStepTimeIncrementationMethodConst;

inline kprCExplicitDynamicsStep::TimeIncrementationMethodEnm
kprCExplicitDynamicsStep::timeIncrementationMethodDef() {
    return kprCExplicitDynamicsStep::AUTOMATIC_GLOBAL;
}

inline bool kprCExplicitDynamicsStep::adiabaticDef() {
    return false;
}
inline double kprCExplicitDynamicsStep::timePeriodDef() {
    return 1.0;
}
inline double kprCExplicitDynamicsStep::scaleFactorDef() {
    return 1.0;
}
inline double kprCExplicitDynamicsStep::linearBulkViscosityDef() {
    return 0.06;
}
inline double kprCExplicitDynamicsStep::quadBulkViscosityDef() {
    return 1.2;
}
inline double kprCExplicitDynamicsStep::userDefinedIncDef() {
    return DBL_MAX;
}
inline double kprCExplicitDynamicsStep::maxIncrementDef() {
    return DBL_MAX;
}

#endif /* kprCExplicitDynamicsStep_h */
