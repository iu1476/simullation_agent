/*   -*- mode: c++ -*-   */
#ifndef kloCLoad_h
#define kloCLoad_h

#ifdef Status
#undef Status
#endif
// Begin local includes
#include <clsIntCOW.h>
#include <clsUid.h>
#include <cowListString.h>
#include <cowArrayCOW.h>
#include <cowList.h>
#include <idbUtils.h>
#include <kprCPropagatingContainer.h>
#include <kprCPropagatingState.h>
#include <kprCStepNameProcedurePair.h>
#include <kprCUtils.h>
#include <mdlPropagationStatus.h>
/*todo
#include <nex_assert.h>
*/
#include <rgnCRegion.h>
#include <rgnCRegionList.h>
#include <typTypeTag.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Symbolic constants

// Class definition of the propagating portion of a load common to all loads
class kloCLoadState
{
protected:
    kloCLoadState();

public:
    virtual ~kloCLoadState();
    virtual kloCLoadState* Copy() const = 0;

    // Services
    virtual void AssertValid() const; // Consistency checking here too
    virtual void Modify(const kloCLoadState&);
    virtual void Propagate();
    virtual bool IsModified() const; // Does not include deactivate flag

    // Methods for checking validity of data in Perturbation Steps
    //   The base class returns values that are correct for most steps and
    //   for most Loads. Consideration must be made when choosing
    //   the default return value as to what is the most prevelant condition
    //   The 'default' condition is given after the declaration.
    virtual bool UseAmplitude(const typTypeTag step ) const; // true
    virtual bool UseComplex(const typTypeTag step ) const; // false

    // If procedure-dependent members do not apply to the
    // given procedure type, mark them as unused
    virtual void ChangeProcedureType(typTypeTag procType);

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    
    kloCLoadState *             DeepCopy() const {
        return (kloCLoadState*)DDBDeepCopyPtr(this, DynTypeId());
    }

    // Class data members
    static const char* loadStateCmd();
    static const char* pythonTypeName();

    bool deactivate; // 8
    mdlPropString amplitude; // 16

    // DDB persistence
    kloCLoadState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    static void CowDtor( clsIntCOW* cow );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(kloCLoadState, cowVirtual);
KPRCPROPAGATING_STATE_DECL(kloCLoadState, kloCStateQuad);

// Base class for load
class kloCLoad
{
    friend class kprCPropagatingContainer<kloCLoad>;

public:
    kloCLoad();
    virtual ~kloCLoad();
    virtual kloCLoad* Copy() const = 0;

    enum DistribTypeEnum 
    { 
        UNIFORM, 
        USER_DEFINED, 
        FIELD,
        DISCRETE_FIELD, 
        HYDROSTATIC,
        STAGNATION,
        VISCOUS,
        TOTAL_FORCE
    };
    DistribTypeEnum DefaultDistribType() const { return UNIFORM; }

    // Query
    virtual bool AllowedInALoadCase() const;
    virtual bool NYIForLoadCase() const;
    bool ValidInALoadCase(const QString& stepName) const;
    void AssertValidInALoadCase(const QString& stepName) const;
    // fieldName in use is filled in by the function with the objects data.
    virtual bool UsesField( QString &fieldNameInUse ) const;

    // If procedure-dependent members do not apply to the
    // given procedure type, mark them as unused
    virtual void ChangeProcedureType(typTypeTag procType);

    virtual void AssertValid() const;         // Consistency checking
    virtual void AssertValidAnyMagnitude() const;         // Consistency checking
    QString CreateStepName() const;
    mdlPropagationStatusEnm Status(const QString& stepName) const;
    mdlListPropagationStatusEnm History() const;
    cowList<kloCStateQuad>& GetStates() { return states; }
    const cowList<kloCStateQuad>& ConstGetStates() const { return states; }

    // Map methods for states
    virtual void SetStateStatusChecks();

    bool Remove(const QString& stepName);
    bool Insert(const QString& stepName, const kloCLoadState&);
    bool IsMember(const QString& stepName) const;

    // Methods
    virtual void Deactivate(const QString& stepName);
    virtual void Move(const QString& fromStepName,
		      const QString& toStepName);
    void Reset(const QString& stepName);
    void ReplaceStep(const QString& stepName);
    virtual void Suppress(bool fromStepSuppression=false, bool allowStepFlagReset=false);
    virtual void Resume(bool fromStepResume=false);
    virtual rgnCRegionList Regions(rgnCRegionType) const;
    virtual cowListString Amplitudes() const;

    bool IsSuppressed() const { return suppressionState != kprC_RESUMED; }
    kprCSuppressionEnm GetSuppressionState() const { return suppressionState; }

    // Class data members
    static const char* copyConstructorCmd();
    static const char* setParametersCmd();
    static const char* modifyParametersCmd();
    static const char* loadCmd();
    static const char* loadRepositoryCmd();
    static const char* nameCmd();
    static const char* typeCmd();
    static const char* regionCmd();
    static const char* historyCmd();
    static const char* createStepNameCmd();
    static const char* deactivateCmd();
    static const char* moveCmd();
    static const char* resetCmd();
    static const char* suppressedCmd();
    static const char* suppressCmd();
    static const char* resumeCmd();
    static const char* statusCmd();
    static const char* amplitudeCmd();
    static const char* amplitudeStateCmd();
    static const char* stepNameCmd();
    static const char* fromStepNameCmd();
    static const char* toStepNameCmd();
    static const char* distributionCmd();
    static const char* distributionTypeCmd();
    static const char* fieldCmd();
    static const char* upgradeLoadMDBCmd();
    static const char* upgradeOperationCmd();

    // Data members common to all loads (+plus private states)
    rgnCRegion region;
    kprCSuppressionEnm suppressionState; // 128, 32
    QString fieldName; // 136, 17; 144, 18

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    
    kloCLoad *             DeepCopy() const {
        return (kloCLoad*)DDBDeepCopyPtr(this, DynTypeId());
    }

    // Helper functions
    kloCStateQuad& GetStateQuad(const QString& stepName);
    const kloCStateQuad& ConstGetStateQuad(const QString& stepName) const;
    void CheckStep( const QString &stepName ) const;
    bool HasStep( const QString &stepName ) const;

    // This method probably repeats the logic contained
    // in kloCutils and may need to be removed.  It was created as a result
    // of consolidating various procedure-based rules.
    virtual bool ValidInPerturbationStep(int procType,
			   bool canUseBaseState = true) const = 0;

    // This should really be named ValidAnalysisStep
    virtual bool ValidInStepButRelaxCheckOnInitial(int procType,
			     bool canUseBaseState=true) const;

    virtual bool ValidInStep( int procType,
			      bool canUseBaseState=true,
			      bool ignoredParameter=false,
			      int ignoredAlso=0) const;

    virtual bool ValidInStep( const kprCStep& aProc,
			      bool canUseBaseState=true,
			      bool ignoredParameter=false,
			      int ignoredAlso=0) const;

    void UpdateStates(); // DO NOT USE, see note in .C file

    // Propagation Utilitiy Functions
    static bool ProcIsModal( const int &procType );
    static bool IsActive(mdlPropagationStatusEnm);
    static bool IsValueComputed(mdlPropagationStatusEnm);
    static bool IsModified(mdlPropagationStatusEnm);
    static bool IsBuiltIn(mdlPropagationStatusEnm);
    static bool IsPropagated(mdlPropagationStatusEnm);
    static bool IsIllegalMove(mdlPropagationStatusEnm);
    virtual bool IsEditable( const QString &stepName ) const;
    virtual const QString GetEditableStepName( const QString &stepName ) const;

    // DDB persistence
    kloCLoad( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    static void CowDtor( clsIntCOW* cow );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

protected:
    virtual bool CheckForZero( const QString &stepName ) const = 0;

private:

    // For updating list of state quads
    void Initialize(const kprCStepNameProcedurePairList&);
    void InsertStep(int pos, const kprCStepNameProcedurePair&);
    void RemoveStep(const QString& name);
    void RenameStep(const QString& oldName, const QString& newName);

    void InitializeStateValues(const kprCStepNameProcedurePairList& ii) {
      Initialize(ii); }

    virtual bool ValidInALoadCase(const QString& stepName, bool assert) const;

    // Synchronize states with steps
    void Sync();

    //cowList<kloCStateQuad> states;
    kloCStateQuadList states; // 152, 38
    clsUid m_ClsUid;
};

// Type symbolic constant
typedef omuPrimEnum<kloCLoad::DistribTypeEnum,1> kloCDistribTypeConst;

COWARRAYCOW2_DECL(kloCLoad, cowVirtual);


inline bool kloCLoad::ValidInALoadCase(const QString& stepName) const
{
    return ValidInALoadCase(stepName, false);
}
inline void kloCLoad::AssertValidInALoadCase(const QString& stepName) const
{
    ValidInALoadCase(stepName, true);
}
#endif /* kloCLoad_h */
