/*   -*- mode: c++ -*-   */
#ifndef kprCSteadyStateModalStep_h
#define kprCSteadyStateModalStep_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kprCSteadyStateModalStep.h
//
// Description:  *Steady State Dynamics,ModalStep procedure class definition.
//

// Includes

// Begin local includes

#include <kprCAnalysisStep.h>
#include <kprCSteadyStateModalFrequency.h>
#include <kprCDirectDamping.h>
#include <kprCStructuralDamping.h>
#include <kprCRayleighDamping.h>
#include <kprCDirectDampingByFrequency.h>
#include <kprCRayleighDampingByFreq.h>
#include <kprCStructDampingByFrequency.h>
#include <kprCCompositeDamping.h>
#include <typTypeTag.h>

#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Class definition

// Steady state modal class

class kprCSteadyStateModalStep : public kprCAnalysisStep
{
public:

    kprCSteadyStateModalStep();
    virtual kprCStep* Copy() const;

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

    // Enum
    enum ScaleEnm { LOGARITHMIC, LINEAR };

    // Data members

    kprCSteadyStateModalFrequencyList frequencyRange;
    ScaleEnm scale;
    bool subdivideUsingEigenfrequencies;

    kprCDirectDampingCOW     directDamping;
    kprCCompositeDampingCOW     compositeDamping;
    kprCRayleighDampingCOW   rayleighDamping;
    kprCStructuralDampingCOW structuralDamping;
    kprCDirectDampingByFrequencyCOW     directDampingByFrequency;
    kprCRayleighDampingByFrequencyCOW   rayleighDampingByFrequency;
    kprCStructuralDampingByFrequencyCOW structuralDampingByFrequency;
    double timePeriod;

    clsUid m_ClsUid;

    // Static data members

    static inline ScaleEnm scaleDef();
    static inline double timePeriodDef();
    static inline bool subdivideUsingEigenfrequenciesDef();

    static const char* constructorCmd();
    static const char* steadyStateModalStepCmd();
    static const char* frequencyRangeCmd();
    static const char* directDampingCmd();
    static const char* compositeDampingCmd();
    static const char* rayleighDampingCmd();
    static const char* structuralDampingCmd();
    static const char* directDampingByFrequencyCmd();
    static const char* rayleighDampingByFrequencyCmd();
    static const char* structuralDampingByFrequencyCmd();
    static const char* scaleCmd();
    static const char* subdivideUsingEigenfrequenciesCmd();

    // Database interface
    kprCSteadyStateModalStep(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
};

typedef omuPrimEnum<kprCSteadyStateModalStep::ScaleEnm, 1> kprCSteadyStateModalStepScaleConst;

inline bool kprCSteadyStateModalStep::subdivideUsingEigenfrequenciesDef() {
    return true;
}
inline kprCSteadyStateModalStep::ScaleEnm kprCSteadyStateModalStep::scaleDef() {
    return kprCSteadyStateModalStep::LOGARITHMIC;
}
inline double kprCSteadyStateModalStep::timePeriodDef() {
    return 0.0;
}
#endif /* kprCSteadyStateModalStep_h */