/*   -*- mode: c++ -*-   */
#ifndef kprCDynamicDAAStep_h
#define kprCDynamicDAAStep_h

// Includes

// Begin local includes
#include <BasicConstants.h>

#include <kprCAnalysisStep.h>
#include <typTypeTag.h>

#include <clsUid.h>
#include <clsxp1DArrayListString.h>
#include <clsxp1DArrayListDouble.h>
#include <clsxp1DArrayListInt.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Class definition

class kprCDynamicDAAStep : public kprCAnalysisStep
{
public:

    kprCDynamicDAAStep();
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

    // Data members

    double fluidSpeed;
    double fluidDensity;
    double fluidDamping;
    double alfa;
    double beta;
    double stepSize;
    int totalSteps;
    int stepSizeCoefficient;
    double variableStepInterval;
    int historyOutputControlCoefficient;
    int daaParallel;

    clsUid m_ClsUid;
    // Static data members

    static const char* constructorCmd();
    static const char* dynamicDAACmd();
    static const char* fluidSpeedCmd();
    static const char* fluidDensityCmd();
    static const char* fluidDampingCmd();
    static const char* alfaCmd();
    static const char* betaCmd();
    static const char* stepSizeCmd();
    static const char* totalStepsCmd();
    static const char* stepSizeCoefficientCmd();
    static const char* variableStepIntervalCmd();
    static const char* historyOutputControlCmd();
    static const char* daaParallelCmd();

    // Static member functions


	virtual typTypeTag DynTypeId() const;
	static typTypeTag TypeId();

public: // Database interface
    kprCDynamicDAAStep(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
};


#endif /* kprC_FrequencyStep_h */