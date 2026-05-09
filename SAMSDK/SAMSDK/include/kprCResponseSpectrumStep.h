/*   -*- mode: c++ -*-   */
#ifndef kprCResponseSpectrumStep_h
#define kprCResponseSpectrumStep_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kprC_ResponseSpectrumStep.h
//
// Description:  Response SpectrumStep procedure class definition.
//

// Includes

// Begin local includes

#include <kprCAnalysisStep.h>
#include <kprCDirectDamping.h>
#include <kprCRayleighDamping.h>
#include <kprCStructuralDamping.h>
#include <kprCResponseSpectrumComponent.h>
#include <kprCCompositeDamping.h>
#include <kprCDirectDampingByFrequency.h>
#include <kprCRayleighDampingByFreq.h>
#include <kprCStructDampingByFrequency.h>
#include <typtypeTag.h>

#include <clsUid.h>

// Forward declarations

class cls_ClassRegistrar;
class cls_ReadVisitor;
class cls_WriteVisitor;


// Response SpectrumStep class

class kprCResponseSpectrumStep: public kprCAnalysisStep
{
public:

    kprCResponseSpectrumStep();
    virtual kprCStep* Copy() const;

    // Enums

    enum CompEnm
    {
		SINGLE_DIRECTION,
		MULTIPLE_DIRECTION_ABSOLUTE_SUM,
		MULTIPLE_DIRECTION_SRSS_SUM
    };

    enum SummationEnm { ABS, CQC, NRL, SRSS, TENP, DSC, GRP };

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

    CompEnm comp;
    SummationEnm summation;
    kprCResponseSpectrumComponentList components;

    kprCDirectDampingCOW     directDamping;

    double timePeriod;

    clsUid m_ClsUid;

    // Static data members
    static inline CompEnm compDef();
    static inline SummationEnm  summationDef();
    static inline double timePeriodDef();

	static const char* constructorCmd();
	static const char* responseSpectrumStepCmd();
	static const char* compCmd();
	static const char* summationCmd();
	static const char* componentsCmd();
	static const char* directDampingCmd();
	

    // Database interface
    kprCResponseSpectrumStep(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
};

typedef omuPrimEnum<kprCResponseSpectrumStep::CompEnm,1> kprCResponseSpectrumStepCompConst;
typedef omuPrimEnum<kprCResponseSpectrumStep::SummationEnm,1> kprCResponseSpectrumStepSummationConst;

inline kprCResponseSpectrumStep::CompEnm kprCResponseSpectrumStep::compDef() {
    return kprCResponseSpectrumStep::SINGLE_DIRECTION;
}
inline kprCResponseSpectrumStep::SummationEnm kprCResponseSpectrumStep::summationDef() {
    return kprCResponseSpectrumStep::ABS;
}
inline double kprCResponseSpectrumStep::timePeriodDef() {
    return 0.0;
}

#endif /* kprCResponseSpectrumStep_h */
