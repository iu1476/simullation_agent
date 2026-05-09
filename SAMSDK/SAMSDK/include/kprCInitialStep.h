#ifndef kprCInitialStep_h
#define kprCInitialStep_h

// Begin local includes
#include <kprCStep.h>

// Initial step class

class kprCInitialStep : public kprCStep
{
public:

    kprCInitialStep();
    virtual ~kprCInitialStep();

    // Virtual methods

    virtual kprCStep* Copy() const;
    virtual bool AllowLoadCases() const { return false; }
    virtual typTypeTag ProcedureType() const { return typNONE; }
    virtual bool Nonmechanical() const { return false; }
    virtual bool Explicit() const { return false; }
    virtual ResponseEnm Response() const { return kprCStep::NOT_APPLICABLE; }
    virtual double TimePeriod() const { return 0.0; }
    virtual NlgeomEnm Nlgeom() const { return kprCStep::NOT_AVAILABLE; }
    virtual void AssertValid() const {};               // Consistency checking
    virtual bool Perturbation() const { return false; }
    virtual bool IsAdiabatic() const { return false; }
    virtual bool AllowAdaptiveMeshDomains() const { return false; };
    virtual void Suppress();
    virtual void Resume();

	virtual typTypeTag DynTypeId() const;
	static typTypeTag TypeId();

    static const char* constructorCmd();
    static const char* interactionPropertyCmd();
    static const char* connectorCmd();
    static const char* constraintCmd();
    static const char* initialConditionCmd();

    static void* Ctor(clsReadVisitor& rv);
    kprCInitialStep(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};

#endif