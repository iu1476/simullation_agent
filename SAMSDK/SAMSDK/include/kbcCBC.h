/*   -*- mode: c++ -*-   */
#ifndef kbcCBC_h
#define kbcCBC_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kbcCBC.h
//
// Description:  BC base class definitions.  The base classes for both the
//               propagating and non-propagating portions of the bc are
//               defined here.
//

// Includes

// Begin local includes
//#include <mem_AllocationOperators.h>

#include <clsIntCOW.h>
#include <clsUid.h>
#include <cowListString.h>
#include <cowArrayCOW.h>
#include <cowList.h>
#include <dtmCDatumRef.h>
#include <kprCStepNameProcedurePair.h>
#include <kprCPropagatingContainer.h>
#include <kprCPropagatingState.h>
#include <kprCUtils.h>
#include <mdlPropagatingAttribute.h>
#include <mdlPropagationStatus.h>
//#include <nexassert.h>
#include <omiComplex.h>
#include <rgnCRegion.h>
#include <rgnCRegionList.h>
#include <typTypeTag.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;
class omiComplex;

// Symbolic constants

// Class definition of the propagating portion of a bc common to all bcs

MDLPROP_ATTR_DECL(omiComplex, kbcCPropComplex);

enum kbcCBucklingCaseEnm
{
    kbcC_NOT_APPLICABLE,
    kbcC_STRESS_PERTURBATION,
    kbcC_BUCKLING_MODES,
    kbcC_PERTURBATION_AND_BUCKLING
};

MDLPROP_ATTR_DECL(kbcCBucklingCaseEnm, kbcCPropBucklingCase);

//class kbcCBCState : public mem_AllocationOperators
class kbcCBCState 
{
protected:
    kbcCBCState();

public:
    virtual ~kbcCBCState();
    virtual kbcCBCState* Copy() const = 0;

    // Services
    virtual void AssertValid() const;     // Consistency checking here too
    virtual void Modify(const kbcCBCState&);
    virtual void Propagate();
    virtual void Zero();
    virtual bool IsModified() const; // Does not include deactivate flag
    virtual bool IsConditionModified() const; // Checks for mdlMODIF_CONDITION_ATT


    /* Methods for checking validity of data in Perturbation Steps
       The base class returns values that are correct for most steps and
       for most BC's. Consideration must be made when choosing
       the default return value as to what is the most prevelant condition

       The 'default' condition is given after the declaration. */
    virtual bool UseAmplitude(const typTypeTag step ) const; // true
    virtual bool UseComplex(const typTypeTag step ) const; // false
    virtual bool UseMagnitude(const typTypeTag step ) const; // true

    // If procedure-dependent members do not apply to the
    // given procedure type, mark them as unused
    virtual void ChangeProcedureType(typTypeTag procType);

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Static class data members
    static const char* bcStateCmd();
    static const char*  pythonTypeName();

    // Class data members
    bool deactivate;
    mdlPropString amplitude;

    // DDB persistence
    kbcCBCState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    static void CowDtor( clsIntCOW* cow );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};

// COW and LIST declaration
COWARRAYCOW2_DECL(kbcCBCState, cowVirtual);
KPRCPROPAGATING_STATE_DECL(kbcCBCState, kbcCStateQuad);


// Base class for bc
//class kbcCBC
class kbcCBC 
{
    friend class kprCPropagatingContainer<kbcCBC>;

public:
    kbcCBC();
    virtual ~kbcCBC();
    virtual kbcCBC* Copy() const = 0;

    // Enums
    enum CategoryEnm
    {
        MECHANICAL,
        THERMAL,
        FLUID,
        ELECTRICAL,
        MASS_DIFFUSION,
        ACOUSTIC,
        OTHER
    };

    enum DistribTypeEnum { UNIFORM, USER_DEFINED, FIELD, DISCRETE_FIELD };

    // Query
    virtual bool AllowedInFlow() const;

    virtual bool AllowedInALoadCase() const;
    virtual bool NYIForLoadCase() const;
    bool ValidInALoadCase(const QString& stepName) const;
    void AssertValidInALoadCase(const QString& stepName) const;

    virtual bool UseBasename(const typTypeTag step ) const; // false
    bool UsesField( QString &fieldNameInUse ) const;

    // If procedure-dependent members do not apply to the
    // given procedure type, mark them as unused
    virtual void ChangeProcedureType(typTypeTag procType);

    virtual CategoryEnm Category() const = 0;
    virtual void AssertValid() const;         // Consistency checking
    virtual QString CreateStepName() const;
    virtual mdlPropagationStatusEnm Status(const QString& stepName) const;
    virtual mdlListPropagationStatusEnm History() const;
    cowList<kbcCStateQuad>& GetStates() { return states; }
    const cowList<kbcCStateQuad>& ConstGetStates() const { return states; }

    virtual bool IsConditionModified(const QString &stepName) const = 0;

    // Map methods for states
    virtual bool Remove(const QString& stepName);
    virtual bool Insert(const QString& stepName, const kbcCBCState&);
    virtual bool IsMember(const QString& stepName) const;

    // Methods
    virtual void Deactivate(const QString& stepName);
    virtual void Move(const QString& fromStep, const QString& toStep);
    virtual void Reset(const QString& stepName);
    virtual void ReplaceStep(const QString& stepName);
    virtual void Suppress(bool fromStepSuppression=false, bool allowStepFlagReset=false);
    virtual void Resume(bool fromStepResume=false);
    virtual rgnCRegionList Regions(rgnCRegionType) const;
    virtual cowListString Amplitudes() const;

    bool IsSuppressed() const { return suppressionState!=kprC_RESUMED; }
    kprCSuppressionEnm GetSuppressionState() const { return suppressionState; }

    // Static class data members
    static const char*  bcCmd();
    static const char*  bcRepositoryCmd();
    static const char*  nameCmd();
    static const char*  categoryCmd();
    static const char*  regionCmd();
    static const char*  csysCmd();
    static const char*  amplitudeCmd();
    static const char*  amplitudeStateCmd();
    static const char*  statusCmd();
    static const char*  setParametersCmd();
    static const char*  modifyParametersCmd();
    static const char*  deactivateCmd();
    static const char*  historyCmd();
    static const char*  createStepNameCmd();
    static const char*  stepNameCmd();
    static const char*  fromStepNameCmd();
    static const char*  toStepNameCmd();
    static const char*  moveCmd();
    static const char*  resetCmd();
    static const char*  suppressCmd();
    static const char*  suppressedCmd();
    static const char*  resumeCmd();
    static const char*  copyConstructorCmd();
    static const char*  upgradeBCMDBCmd();
    static const char*  distributionCmd();
    static const char*  distributionTypeCmd();
    static const char*  fieldNameCmd();

    static const char*  globalCsysName();

    // Data members common to all bcs
    kprCSuppressionEnm suppressionState; // 8, 2
    rgnCRegion region; // 16
    dtmCDatumRef csys; // 136
    QString fieldName; // 208, 26; 216, 27
    DistribTypeEnum distribution; // 224, 56

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Helper functions
    kbcCStateQuad& GetStateQuad(const QString& stepName);
    const kbcCStateQuad& ConstGetStateQuad(const QString& stepName) const;
    void CheckStep( const QString &stepName ) const; // Throws exception for inactive steps
    bool HasStep( const QString &stepName ) const;
    virtual bool ValidInStepButRelaxCheckOnInitial(int step,
				bool canUseBaseStates = true) const;

    virtual bool ValidInStep( int procType,
			      bool canUseBaseState=true,
			      bool ignoredParameter=false,
			      int ignoredAlso=0) const;

    virtual bool ValidInStep( const kprCStep& aProc,
			      bool canUseBaseState=true,
			      bool ignoredParameter=false,
			      int ignoredAlso=0) const;

    // This method probably repeats the logic contained
    // in kbcC_utils and may need to be removed.  It was created as a result
    // of consolidating various procedure-based rules.
    virtual bool ValidInPerturbationStep(int procType,
				     bool canUseBaseState=true) const = 0;

    virtual void UpdateStates(); // DO NOT USE, see note in .C file


    // Propagation Utilitiy Functions
    static bool ProcIsModal( const int &procType );
    static bool IsValueComputed(mdlPropagationStatusEnm);
    static bool IsModified(mdlPropagationStatusEnm);
    static bool IsIllegalMove(mdlPropagationStatusEnm);
    // Non Static so they can be virutally inherited
    virtual bool IsActive(mdlPropagationStatusEnm) const;
    virtual bool IsPropagated(mdlPropagationStatusEnm) const;
    virtual bool IsBuiltIn(mdlPropagationStatusEnm) const;
    virtual bool IsEditable( const QString &stepName ) const;
    virtual const QString GetEditableStepName( const QString &stepName ) const;

    // DDB persistence
    kbcCBC( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    static void CowDtor( clsIntCOW* cow );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    // For updating list of state quads
    virtual void Initialize(const kprCStepNameProcedurePairList&);
    virtual void InsertStep(int pos, const kprCStepNameProcedurePair&);
    virtual void RemoveStep(const QString& name);
    virtual void RenameStep(const QString& oName, const QString& nName);

    virtual void InitializeStateValues(const kprCStepNameProcedurePairList& ii) {
      Initialize(ii); }

    virtual bool ValidInALoadCase(const QString& stepName, bool assert) const;

    // Synchronize states with steps
    virtual void Sync();

    // State information
    //cow_List<kbcCStateQuad> states;
    kbcCStateQuadList states; // 232, 58
    clsUid m_ClsUid;
};

// Symbolic constants
typedef omuPrimEnum<kbcCBC::CategoryEnm,1> kbcCBCCategoryConst;
typedef omuPrimEnum<kbcCBC::DistribTypeEnum,1> kbcCDistribTypeConst;
typedef omuPrimEnum<kbcCBucklingCaseEnm,1> kbcCBuckleCaseConst;  // FIX when really propagating

// Macros

COWARRAYCOW2_DECL(kbcCBC, cowVirtual);



inline bool
kbcCBC::ValidInALoadCase(const QString& stepName) const
{
  return ValidInALoadCase(stepName, false);
}
inline void
kbcCBC::AssertValidInALoadCase(const QString& stepName) const
{
  ValidInALoadCase(stepName, true);
}

#endif /* kbcCBC_h */
