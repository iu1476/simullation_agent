/*   -*- mode: c++ -*-   */
#ifndef kprCStaticLinearPerturbationStep_h
#define kprCStaticLinearPerturbationStep_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kprCStaticLinearPerturbationStep.h
//
// Description:  Static Linear PerturbationStep procedure class definition.
//

// Includes

// Begin local includes

#include <kprCAnalysisStep.h>

#include <typTypeTag.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Class definition

class kprCStaticLinearPerturbationStep : public kprCAnalysisStep
{
public:

    kprCStaticLinearPerturbationStep();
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

    double timePeriod;

    // Static data members

    static const char* constructorCmd();
    static const char* staticLinearPerturbationStepCmd();
    static inline double timePeriodDef();

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public: // Database interface
    kprCStaticLinearPerturbationStep(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

private:
    clsUid m_ClsUid;
};

inline double kprCStaticLinearPerturbationStep::timePeriodDef()
{
    return 0.0;
}

#endif /* kprCStaticLinearPerturbationStep_h */
