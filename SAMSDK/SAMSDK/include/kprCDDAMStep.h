/*   -*- mode: c++ -*-   */
#ifndef kprCDDAMStep_h
#define kprCDDAMStep_h

// Includes

// Begin local includes
#include <BasicConstants.h>

#include <kprCAnalysisStep.h>
#include <typTypeTag.h>

#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Class definition

class kprCDDAMStep : public kprCAnalysisStep
{
public:

	kprCDDAMStep();
	virtual kprCStep* Copy() const;

	// EnumSURFACE_SHIP
	enum PlateformEnm { SURFACE_SHIP, SUBMARINE };
	enum MountingEnm { HULL,DECK,SHELL_PLATING };
	enum DeformationEnm { ELASTIC, ELASTIC_PLASTIC};
	enum AttackDriectionEnm { FORE_AFT,ATHWARTSHIP,VERTICAL};
	enum ExcitationsEnm {SINGLE_DIRECTION};
	enum SummationsEnm { NRL,ABS,SRSS,CQC,TENP};
	enum SolutionMethodEnm { DDAM, DDAM_CSM };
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

	PlateformEnm plateform;
	MountingEnm mounting;
	DeformationEnm deformation;
	AttackDriectionEnm attackDriection;
	ExcitationsEnm excitations;
	SummationsEnm summations;
	SolutionMethodEnm solutionMethod;

	double direX;
	double direY;
	double direZ;
	double scaleFactor;
	double minIndividual;
	double minCumulative;
	double damping;
	double cutoffFrequency;

	clsUid m_ClsUid;
	// Static data members

	static inline PlateformEnm plateformDef();
	static inline MountingEnm mountingDef();
	static inline DeformationEnm deformationDef();
	static inline AttackDriectionEnm attackDriectionDef();
	static inline ExcitationsEnm excitationsDef();
	static inline SummationsEnm summationsDef();
	static inline SolutionMethodEnm solutionMethodDef();

	static const char* constructorCmd();
	static const char* DDAMStepCmd();
	static const char* plateformCmd();
	static const char* mountingCmd();
	static const char* deformationCmd();
	static const char* attackDriectionCmd();
	static const char* excitationsCmd();
	static const char* summationsCmd();
	static const char* solutionMethodCmd();
	static const char* direXCmd();
	static const char* direYCmd();
	static const char* direZCmd();
	static const char* scaleFactorCmd();
	static const char* minIndividualCmd();
	static const char* minCumulativeCmd();
	static const char* dampingCmd();
	static const char* cutOffFrequencyCmd();

	// Static member functions


	virtual typTypeTag DynTypeId() const;
	static typTypeTag TypeId();

public: // Database interface
	kprCDDAMStep(const clsReadVisitor& rv);
	static void* Ctor(clsReadVisitor& rv);
	static void InitializeMetadata(clsClassRegistrar& reg);
	virtual void DBWrite(const clsWriteVisitor& wv) const;
};

typedef omuPrimEnum<kprCDDAMStep::PlateformEnm, 1> kprCDDAMStepPlateformConst;
typedef omuPrimEnum<kprCDDAMStep::MountingEnm, 1> kprCDDAMStepMountingConst;
typedef omuPrimEnum<kprCDDAMStep::DeformationEnm, 1> kprCDDAMStepDeformationConst;
typedef omuPrimEnum<kprCDDAMStep::AttackDriectionEnm, 1> kprCDDAMStepAttackDriecrionConst;
typedef omuPrimEnum<kprCDDAMStep::ExcitationsEnm, 1> kprCDDAMStepExcitationsConst;
typedef omuPrimEnum<kprCDDAMStep::SummationsEnm, 1> kprCDDAMStepSummationsConst;
typedef omuPrimEnum<kprCDDAMStep::SolutionMethodEnm, 1> kprCDDAMStepSolutionMethodConst;


inline kprCDDAMStep::PlateformEnm kprCDDAMStep::plateformDef()
{
	return kprCDDAMStep::SURFACE_SHIP;
}

inline kprCDDAMStep::MountingEnm kprCDDAMStep::mountingDef()
{
	return kprCDDAMStep::HULL;
}

inline kprCDDAMStep::DeformationEnm kprCDDAMStep::deformationDef()
{
	return kprCDDAMStep::ELASTIC;
}

inline kprCDDAMStep::AttackDriectionEnm kprCDDAMStep::attackDriectionDef()
{
	return kprCDDAMStep::FORE_AFT;
}

inline kprCDDAMStep::ExcitationsEnm kprCDDAMStep::excitationsDef()
{
	return kprCDDAMStep::SINGLE_DIRECTION;
}

inline kprCDDAMStep::SummationsEnm kprCDDAMStep::summationsDef()
{
	return kprCDDAMStep::NRL;
}

inline kprCDDAMStep::SolutionMethodEnm kprCDDAMStep::solutionMethodDef()
{
	return kprCDDAMStep::DDAM;
}

#endif