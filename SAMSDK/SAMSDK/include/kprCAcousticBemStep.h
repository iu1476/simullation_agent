/*   -*- mode: c++ -*-   */
#ifndef kprCAcousticBemStep_h
#define kprCAcousticBemStep_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kprCAcousticBemStep.h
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

class kprCAcousticBemStep: public kprCAnalysisStep
{
  public:

    kprCAcousticBemStep();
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
    enum ProblemEnm { RADIATION , SCATTERING };
	enum RegionEnm { INNER, OUTER , BILATERAL };
	enum SolverEnm{ SOLVER_GENERAL, SOLVER_FMM };


    // Data members

    FactorizationEnm factorization;
    kprCSteadyStateDirectFrequencyList frequencyRange;
	ProblemEnm problem;
	RegionEnm region;
	SolverEnm solver;
	int maxl;
	int levmx;
	int nexp;
	int ntylr;
	float tolerance;

    double timePeriod;
    bool frictionDamping;
    bool subdivideUsingEigenfrequencies;


    clsUid m_ClsUid;

    // Static data members

    static inline FactorizationEnm factorizationDef();
    static inline ProblemEnm problemDef();
	static inline RegionEnm regionDef();
	static inline SolverEnm solverDef();

    static inline double timePeriodDef();
    static inline bool frictionDampingDef();
    static inline bool subdivideUsingEigenfrequenciesDef();

    static const char* constructorCmd();
    static const char* steadyStateDirectStepCmd();
    static const char* factorizationCmd();
    static const char* frequencyRangeCmd();
	static const char* chiefRangeCmd();
	static const char* regionCmd();
	static const char* solverCmd();
	static const char* problemCmd();
	static const char* maxlCmd();
	static const char* levmxCmd();
	static const char* nexpCmd();
	static const char* ntylrCmd();
	static const char* toleranceCmd();



    // Database interface
    kprCAcousticBemStep(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
};

typedef omuPrimEnum<kprCAcousticBemStep::FactorizationEnm,1>
kprCAcousticBemStepFactorizationConst;

typedef omuPrimEnum<kprCAcousticBemStep::ProblemEnm,1> kprCAcousticBemStepProblemConst;
typedef omuPrimEnum<kprCAcousticBemStep::RegionEnm, 1> kprCAcousticBemStepRegionConst;
typedef omuPrimEnum<kprCAcousticBemStep::SolverEnm, 1> kprCAcousticBemStepSolverConst;


inline kprCAcousticBemStep::FactorizationEnm kprCAcousticBemStep::factorizationDef() {
    return kprCAcousticBemStep::COMPLEX;
}
inline bool kprCAcousticBemStep::subdivideUsingEigenfrequenciesDef() {
    return false;
}
inline kprCAcousticBemStep::ProblemEnm kprCAcousticBemStep::problemDef() {
    return kprCAcousticBemStep::RADIATION;
}
inline kprCAcousticBemStep::RegionEnm kprCAcousticBemStep::regionDef() {
	return kprCAcousticBemStep::OUTER;
}
inline kprCAcousticBemStep::SolverEnm kprCAcousticBemStep::solverDef() {
	return kprCAcousticBemStep::SOLVER_GENERAL;
}
inline double kprCAcousticBemStep::timePeriodDef() {
    return 0.0;
}
inline bool kprCAcousticBemStep::frictionDampingDef() {
    return false;
}

#endif /* kprCAcousticBemStep_h */
