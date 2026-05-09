/*   -*- mode: c++ -*-   */
#ifndef kpfCField_h
#define kpfCField_h

// File Name: kpfCField.h
// Description:  Field base class definitions.  The base classes for both the
//               propagating and non-propagating portions of the field are
//               defined here.

// Begin local includes
#include <clsIntCOW.h>
#include <clsUid.h>
#include <cowListString.h>
#include <cowArrayCOW.h>
#include <cowList.h>
#include <kprCPropagatingContainer.h>
#include <kprCPropagatingState.h>
#include <kprCStepNameProcedurePair.h>
#include <kprCUtils.h>
#include <mdlPropagationStatus.h>
//#include <memAllocationOperators.h>
#include <rgnCRegion.h>
#include <rgnCRegionList.h>

#undef Status // Repair damage done by X via xincs.h

class clsReadVisitor;
class clsClassRegistrar;

class kpfCFieldState  
{
protected:
    kpfCFieldState();

public:
    virtual ~kpfCFieldState();
    virtual kpfCFieldState* Copy() const = 0;

    virtual void AssertValid() const;         // Consistency checking here too
    virtual void Modify(const kpfCFieldState&);
    virtual void Propagate();
    virtual bool IsModified() const; // Does not include deactivate flag
    virtual bool UseAmplitude(const typTypeTag step ) const; // true
    virtual bool UseComplex(const typTypeTag step ) const; // false

    virtual void ChangeProcedureType(typTypeTag procType);

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    static const char* fieldStateCmd();
    static const char* pythonTypeName();
    static const char* deprecatedFieldStateCmd();
    static const char* deprecatedPythonTypeName();

    bool deactivate;
    mdlPropString amplitude;

    kpfCFieldState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    static void CowDtor( clsIntCOW* cow );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(kpfCFieldState, cowVirtual);
KPRCPROPAGATING_STATE_DECL(kpfCFieldState, kpfCStateQuad);


class kpfCField
{
    friend class kprCPropagatingContainer<kpfCField>;

public:
    kpfCField();
    virtual ~kpfCField();
    virtual kpfCField* Copy() const = 0;

    enum DistribTypeEnum { UNIFORM = 0, USER_DEFINED, GEOSTATIC, FROM_FILE,
                           FROM_FILE_AND_USER_DEFINED, LINEAR,
                           FIELD, DISCRETE_FIELD};
    // yes the ENUM values are confusing. If you have a better suggestion....
    enum kpfCSimpleDistribTypeEnum { MAGNITUDE, FIELD_ANALYTICAL,
                                      FIELD_DISCRETE };

    virtual DistribTypeEnum DefaultDistribType() const {return UNIFORM;}
    virtual kpfCSimpleDistribTypeEnum DefaultSimpleDistribType() const {return MAGNITUDE;}

    // fieldName in use is filled in by the function with the objects data.
    virtual bool UsesField( QString &fieldNameInUse ) const;
    virtual bool UsesField() const;

    virtual bool AllowedInALoadCase() const;
    virtual bool NYIForLoadCase() const;
    bool ValidInALoadCase(const QString& stepName) const;
    void AssertValidInALoadCase(const QString& stepName) const;

    virtual void AssertValid() const;         // Consistency checking
    QString CreateStepName() const;
    mdlPropagationStatusEnm Status(const QString& stepName) const;
    mdlListPropagationStatusEnm History() const;
    cowList<kpfCStateQuad>& GetStates() { return states; }
    const cowList<kpfCStateQuad>& ConstGetStates() const { return states; }

    // Map methods for states
    bool Remove(const QString& stepName);
    bool Insert(const QString& stepName, const kpfCFieldState&);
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

    bool IsSuppressed() const { return suppressionState!=kprC_RESUMED; }
    kprCSuppressionEnm GetSuppressionState() const { return suppressionState; }

    // Class data members
    static const char* copyConstructorCmd();
    static const char* setParametersCmd();
    static const char* modifyParametersCmd();
    static const char* fieldCmd();
    static const char* fieldRepositoryCmd();
    static const char* nameCmd();
    static const char* typeCmd();
    static const char* regionCmd();
    static const char* historyCmd();
    static const char* createStepNameCmd();
    static const char* moveCmd();
    static const char* suppressCmd();
    static const char* suppressedCmd();
    static const char* resumeCmd();
    static const char* statusCmd();
    static const char* amplitudeCmd();
    static const char* amplitudeStateCmd();
    static const char* stepNameCmd();
    static const char* fromStepNameCmd();
    static const char* toStepNameCmd();
    static const char* distributionCmd();
    static const char* distributionTypeCmd();
    static const char* magnitudeCmd();
    static const char* magnitudeStateCmd();
    static const char* upgradeMdbCmd();
    static const char* resetToInitialCmd();
    static const char* resetToPropagatedCmd();
    static const char* fieldNameCmd();

    // Deprecated commands for initial conditions
    static const char* deprecatedIcCmd();
    static const char* deprecatedCopyConstructorCmd();
    static const char* deprecatedNameCmd();
    // Deprecated commands for fields -> predefinedFields in v6.6
    static const char* deprecatedCopyConstructorCmd2();
    static const char* deprecatedFieldCmd();
    static const char* deprecatedFieldRepositoryCmd();

    // Data members common to "all" fields
    DistribTypeEnum distribution;
    rgnCRegion region;
    kprCSuppressionEnm suppressionState; 
    QString fieldName;

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Helper functions

    kpfCStateQuad& GetStateQuad(const QString& stepName);
    const kpfCStateQuad& ConstGetStateQuad(const QString& stepName) const;
    void CheckStep( const QString &stepName ) const;
    bool HasStep( const QString &stepName ) const;
    virtual bool ValidInStep( int procType,
			      bool canUseBaseState,
			      bool missingAnalysisStep,
			      int generalAnalysisProcType) const;

    virtual bool ValidInStep( const kprCStep& aProc, 
			      bool canUseBaseState=true,
			      bool missingAnalysisStep=false, 
			      int generalAnalysisProcType=0) const;

    virtual bool ValidInStepButRelaxCheckOnInitial(int procType,
                                            bool canUseBaseState = true) const;
    virtual bool ValidInPerturbationStep(int procType,
                                            bool canUseBaseState=true) const = 0;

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
    kpfCField( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    static void CowDtor( clsIntCOW* cow );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

protected:
    virtual bool CheckForZero( const QString &stepName ) const { return false; }
    virtual bool CheckForZero() const {return false;};

private:
    // For updating list of state quads
    void Initialize(const kprCStepNameProcedurePairList&);
    void InsertStep(int pos, const kprCStepNameProcedurePair&);
    void RemoveStep(const QString& name);
    void RenameStep(const QString& oldName, const QString& newName);

    void InitializeStateValues(const kprCStepNameProcedurePairList& ii) {
      Initialize(ii); }

    virtual bool ValidInALoadCase(const QString& stepName, bool assert) const;
    void Sync();

    kpfCStateQuadList states;
    clsUid m_ClsUid;
};

// Type symbolic constant
typedef omuPrimEnum<kpfCField::DistribTypeEnum,2> kpfCDistribTypeConst;
typedef omuPrimEnum<kpfCField::kpfCSimpleDistribTypeEnum,1> kpfCSimpleDistribTypeConst;

// Macros
COWARRAYCOW2_DECL(kpfCField, cowVirtual);



#endif /* kpfCField_h */
