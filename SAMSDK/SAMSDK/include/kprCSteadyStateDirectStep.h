/*   -*- mode: c++ -*-   */
#ifndef kprCSteadyStateDirectStep_h
#define kprCSteadyStateDirectStep_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kprCSteadyStateDirectStep.h
//
// Description:  *Steady State Dynamics,DirectStep procedure class definition.
//

// Includes

// Begin local includes

#include <kprCAnalysisStep.h>
#include <kprCSteadyStateDirectFrequency.h>

#include <typTypeTag.h>

#include <clsUid.h>
#include <clsIntCOW.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Steady state direct class

class kprCSteadyStateDirectStep: public kprCAnalysisStep
{
  public:

    kprCSteadyStateDirectStep();
    virtual kprCStep* Copy() const;

    // Enum

    enum FactorizationEnm { REAL_ONLY, COMPLEX };

    // Services

    virtual bool Perturbation() const;
    virtual typTypeTag ProcedureType() const;
    virtual bool AllowLoadCases() const;
    virtual bool Explicit() const;
    virtual double TimePeriod() const;
    virtual NlgeomEnm Nlgeom() const;
    virtual void AssertValid() const;               // Consistency checking
    virtual bool Nonmechanical() const;
    virtual bool IsAdiabatic() const;
    virtual kprCStep::ResponseEnm Response() const;

    // Enum
    enum ScaleEnm { LOGARITHMIC, LINEAR };
	enum UseEnm { ON, OFF };


    // Data members

    FactorizationEnm factorization;
    kprCSteadyStateDirectFrequencyList frequencyRange;
    ScaleEnm scale;
	UseEnm useEnm;
    double timePeriod;
    bool frictionDamping;
    bool subdivideUsingEigenfrequencies;

    clsUid m_ClsUid;

    // Static data members

    static inline FactorizationEnm factorizationDef();
    static inline ScaleEnm scaleDef();
	static inline UseEnm useEnmDef();

    static inline double timePeriodDef();
    static inline bool frictionDampingDef();
    static inline bool subdivideUsingEigenfrequenciesDef();

    static const char* constructorCmd();
    static const char* steadyStateDirectStepCmd();
    static const char* factorizationCmd();
    static const char* frequencyRangeCmd();
    static const char* scaleCmd();
    static const char* frictionDampingCmd();
    static const char* subdivideUsingEigenfrequenciesCmd();

    // Database interface
    kprCSteadyStateDirectStep(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
};

typedef omuPrimEnum<kprCSteadyStateDirectStep::FactorizationEnm,1>kprCSteadyStateDirectStepFactorizationConst;
typedef omuPrimEnum<kprCSteadyStateDirectStep::ScaleEnm,1> kprCSteadyStateDirectStepScaleConst;
typedef omuPrimEnum<kprCSteadyStateDirectStep::UseEnm, 1> kprCSteadyStateDirectStepUseEnmConst;



inline kprCSteadyStateDirectStep::FactorizationEnm kprCSteadyStateDirectStep::factorizationDef() {
    return kprCSteadyStateDirectStep::COMPLEX;
}
inline bool kprCSteadyStateDirectStep::subdivideUsingEigenfrequenciesDef() {
    return false;
}
inline kprCSteadyStateDirectStep::ScaleEnm kprCSteadyStateDirectStep::scaleDef() {
    return kprCSteadyStateDirectStep::LOGARITHMIC;
}

inline kprCSteadyStateDirectStep::UseEnm kprCSteadyStateDirectStep::useEnmDef() {
	return kprCSteadyStateDirectStep::OFF;
}


inline double kprCSteadyStateDirectStep::timePeriodDef() {
    return 0.0;
}
inline bool kprCSteadyStateDirectStep::frictionDampingDef() {
    return false;
}

#endif /* kprCSteadyStateDirectStep_h */
