/*   -*- mode: c++ -*-   */
#ifndef korCOutput_h
#define korCOutput_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: korCOutput.h
//
// Description:  Output base class definitions.  The base classes for both the
//               propagating and non-propagating portions are
//               defined here.
//

// Includes
#ifdef Status
#undef Status
#endif

// Begin local includes
#include <kprCTypeUtils.h>
#include <kprCPropagatingContainer.h>
#include <kprCPropagatingState.h>
#include <kprCStepNameProcedurePair.h>
#include <mdlPropagationStatus.h>
#include <kprCUtils.h>
#include <rgnCRegion.h>
#include <rgnCRegionList.h>
#include <korCDomainTypes.h>

#include <cowArrayCOW.h>
#include <cowList.h>
#include <cowListString.h>
#include <omuPrimEnum.h>

#include <clsUid.h>
#include <clsIntCOW.h>
#include <clsxp1DArrayInt.h>
#include <clsxp1DArrayListString.h>

#include <typTypeTag.h>
#include <nexAssert.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Enum
enum korCVariablesTypeEnm 
{
    korC_NO_OUTPUT_VARIABLES, 
    korC_PRESELECT,
    korC_ALL, 
    korC_CONTACT_PRESELECT,
    korC_ELEMENT_PRESELECT, 
    korC_ENERGY_PRESELECT,
    korC_INCREMENTATION_PRESELECT, 
    korC_NODE_PRESELECT, 
    korC_INTEGRATED_PRESELECT,
    korC_CONTACT_ALL, 
    korC_ELEMENT_ALL,
    korC_ENERGY_ALL,
    korC_INCREMENTATION_ALL, 
    korC_MODAL_ALL, 
    korC_NODE_ALL,
    korC_RADIATION_ALL, 
    korC_INTEGRATED_ALL
};

typedef omuPrimEnum<korCVariablesTypeEnm,1> korCVariablesTypeConst;

enum korCTypeEnm 
{
    korC_FREQUENCY,
    korC_NUMBER_INTERVALS,
    korC_TIME_INTERVAL,
    korC_MODES,
    korC_INVALID,
    korC_TIME_POINT
};
typedef omuPrimEnum<korCTypeEnm, 1> korCTypeConst;

// Macros
MDLPROP_ATTR_DECL(korCVariablesTypeEnm, korCVariablesType);
MDLPROP_ATTR_DECL(korCTypeEnm, korCType);

// Symbolic constants

// Class definition of the propagating portion common to all

class korCOutputState
{
protected:
    korCOutputState();

public:
    virtual ~korCOutputState();
    virtual korCOutputState* Copy() const = 0;

    // Services

    virtual bool ValidInAnalysisProcedure(const kprCStep& step, const bool canUseBaseState = true) const;

    virtual bool ValidOutputType(korCTypeEnm outputType, const kprCStep& step) const = 0;

    virtual bool IsField() const = 0;
    bool IsHistory() const { return !IsField(); }

    virtual cowListString GetInvalidVariables(const cowListString&, typTypeTag procedureType) const = 0;
    virtual cowListString GetInvalidVariables(typTypeTag procedureType) const = 0;

    // Used by step replacement mechanism to retain attributes
    virtual void ChangeFrequencyType(kprCStep& step) = 0;
    void ChangeProcedureType(kprCStep& step, bool isCreateState);

    // Convenience method to "clean up" output variables as needed
    virtual void ReconstructVariables(typTypeTag procedureType) = 0;

    void SortVariables();

    // Convenience method to convert symbols to variables
    virtual void ConvertVariablesSymbolToVariables(typTypeTag procedureType) = 0;
    virtual void ConvertVariablesToVariablesSymbol(typTypeTag procedureType) = 0;

protected:
    void ConvertSymbolToVariables(typTypeTag procedureType, bool isField);
    void ConvertVariablesToSymbol(typTypeTag procedureType, bool isField);

public:
     // Consistency checking here too
    virtual void Modify(const korCOutputState&);
    virtual void Propagate();
    virtual bool IsModified() const; // Does not include deactivate flag
    virtual void AssertValid() const;

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();


    // Class data members

    bool deactivate; // 8

    // "Frequency" data members
    mdlPropInt frequency; // 16
    mdlPropInt numIntervals; // 40
    mdlPropDouble timeInterval; // 64
    mdlProp1DArrayInt modes; // 96

    mdlPropListString variables; // 160
    korCVariablesType variablesType; // 224, 28
    korCType type; // 248, 31

    mdlPropString timePoint; // 272

    // DDB persistence
    korCOutputState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    static void CowDtor( clsIntCOW* cow );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

    static inline bool timeMarksDef( typTypeTag procType );

private:
    clsUid m_ClsUid;
};

// COW and LIST declaration

COWARRAYCOW2_DECL(korCOutputState, cowVirtual);
KPRCPROPAGATING_STATE_DECL(korCOutputState, korCStateQuad);



// Base class

class korCOutput
{
    friend class kprCPropagatingContainer<korCOutput>;

public:
    korCOutput();
    virtual ~korCOutput();
    virtual korCOutput* Copy() const = 0;

    // Enum
    enum ModelEnm {MODEL};
    enum AllModesEnm {ALL};
    enum EveryTimeIncrementEnm {EVERY_TIME_INCREMENT};
    enum DefaultSectionPointsEnm {DEFAULT};
    enum LastIncrementEnm {LAST_INCREMENT};
    enum RebarEnm { EXCLUDE, INCLUDE, ONLY };
    enum LocationMethodEnm { ALL_LOCATIONS, SPECIFIED, TYPED_IN }; 


    // Query

    virtual korCDomainTypeEnm DomainType() const;

    virtual void AssertValid() const;
    void AssertValid(const korCStateQuad&) const;
    void AssertValidVariables(const korCStateQuad&) const;

    // This method exists in 2 versions.  Avoid using the one that takes a type tag
    // since it's a more relaxed check.
    virtual bool ValidInStep( int procType,
			      bool canUseBaseState=true,
			      bool ignoredParameter=false,
			      int ignoredAlso=0) const;
    virtual bool ValidInStep( const kprCStep& aProc,
			      bool canUseBaseState=true,
			      bool ignoredParameter=false,
			      int ignoredAlso=0) const;

    virtual bool ValidInAnalysisProcedure(const kprCStep& aProc,
			   const bool canUseBaseState = true) const;

    QString CreateStepName() const;
    mdlPropagationStatusEnm Status(const QString& stepName) const;
    mdlListPropagationStatusEnm History() const;
    cowList<korCStateQuad>& GetStates() { return states; }
    const cowList<korCStateQuad>& ConstGetStates() const { return states; }

    void ChangeProcedureType(kprCStep&, const QString&);

    // Map methods for states
    virtual void SetStateStatusChecks();

    bool Remove(const QString& stepName);
    bool Insert(const QString& stepName, const korCOutputState&);
    bool IsMember(const QString& stepName) const;

    // Methods
    virtual void Deactivate(const QString& stepName);
    virtual void Move(const QString& fromStepName,
		      const QString& toStepName);
    void Reset(const QString& stepName);
    void ReplaceStep(const QString& stepName);
    virtual void Suppress(bool fromStepSuppression=false, bool allowStepFlagReset=false);
    virtual void Resume(bool fromStepResume=false);

    virtual void ClearNonFlowParameters();

    bool IsSuppressed() const { return suppressionState != kprC_RESUMED; }
    kprCSuppressionEnm GetSuppressionState() const { return suppressionState; }

    void ClearBaseDomains();

    virtual rgnCRegionList Regions(rgnCRegionType) const;


    // Class data members

    static const char* setParametersCmd();
    static const char* modifyParametersCmd();
    static const char* nameCmd();
    static const char* regionCmd();
    static const char* historyCmd();
    static const char* createStepNameCmd();
    static const char* deactivateCmd();
    static const char* moveCmd();
    static const char* resetCmd();
    static const char* suppressCmd();
    static const char* suppressedCmd();
    static const char* resumeCmd();
    static const char* statusCmd();
    static const char* stepNameCmd();
    static const char* fromStepNameCmd();
    static const char* toStepNameCmd();
    static const char* boltLoadCmd();
    static const char* connectorsCmd();
    static const char* interactionsCmd();
    static const char* fastenersCmd();
    static const char* sectionPointsCmd();
    static const char* typeCmd();
    static const char* typeStateCmd();
    static const char* procedureTypeCmd();
    static const char* variablesCmd();
    static const char* variablesStateCmd();
    static const char* frequencyCmd();
    static const char* frequencyStateCmd();
    static const char* numIntervalsCmd();
    static const char* numIntervalsStateCmd();
    static const char* timeIntervalCmd();
    static const char* timeIntervalStateCmd();
    static const char* modesCmd();
    static const char* modesStateCmd();
    static const char* upgradeOutputMDBCmd();
    static const char* rebarCmd();
    static const char* filterCmd();
    static const char* timePointCmd();
    static const char* timePointStateCmd();
    static const char* frequencyTypeCmd();

    // Layups
    static const char* layupNamesCmd();
    static const char* layupLocationMethodCmd();
    static const char* outputAtPlyTopCmd();
    static const char* outputAtPlyMidCmd();
    static const char* outputAtPlyBottomCmd();

    // Defaults
    static inline RebarEnm rebarDef();

    // Common data members

    kprCSuppressionEnm suppressionState; // 8, 2

    // Members that determine the domain
    rgnCRegion region; // 16
    QString boltLoad; // 136, 17; 144, 18

    clsxp1DArrayListString connectors; // 152
    clsxp1DArrayListString interactions; // 200
    QString fasteners; // 248, 31; 256, 32

    // Layups
    clsxp1DArrayListString layupNames; // 264
    LocationMethodEnm layupLocationMethod; // 312, 78
    bool outputAtPlyTop, outputAtPlyMid, outputAtPlyBottom; // 316, 317, 318

    clsxp1DArrayInt sectionPoints; // 320
    RebarEnm rebar; // 360, 90
    QString filter; // 368, 46; 356, 47

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    // Helper functions

    korCStateQuad& GetStateQuad(const QString& stepName);
    const korCStateQuad& ConstGetStateQuad(const QString& stepName) const;
    void CheckStep( const QString &stepName ) const;
    bool HasStep( const QString &stepName ) const;

    virtual bool IsField() const = 0;
    bool IsHistory() const { return !IsField(); }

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
    korCOutput( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    static void CowDtor( clsIntCOW* cow );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

protected:

    // For updating list of state quads

    void Initialize(const kprCStepNameProcedurePairList&);
    void InsertStep(int pos, const kprCStepNameProcedurePair&);
    void RemoveStep(const QString& name);
    void RenameStep(const QString& oldName, const QString& newName);

    void InitializeStateValues(const kprCStepNameProcedurePairList& ii) 
    {
        Initialize(ii);
    }

    // Synchronize states with steps

    void Sync();

    // State information

    //cowList<korCStateQuad> states;
    korCStateQuadList states; // 384, 96

private:
    clsUid m_ClsUid;

};

// Type symbolic constant

typedef omuPrimEnum<korCOutput::RebarEnm,1> korCRebarConst;
typedef omuPrimEnum<korCOutput::ModelEnm,1> korCModelConst;
typedef omuPrimEnum<korCOutput::AllModesEnm,1> korCAllModesConst;
typedef omuPrimEnum<korCOutput::EveryTimeIncrementEnm,1> korCEveryTimeIncrementConst;
typedef omuPrimEnum<korCOutput::DefaultSectionPointsEnm,1> korCDefaultSectionPointsConst;
typedef omuPrimEnum<korCOutput::LastIncrementEnm,1> korCLastIncrementConst;
typedef omuPrimEnum<korCOutput::LocationMethodEnm,1> korCLocationMethodConst;
// Macros
COWARRAYCOW2_DECL(korCOutput, cowVirtual);


// Function to determine the output type for a given step type.
korCTypeEnm korCDefaultOutputType(int procType, bool field);

inline korCOutput::RebarEnm korCOutput::rebarDef() 
{
    return korCOutput::EXCLUDE;
}
inline bool korCOutputState::timeMarksDef( typTypeTag procedureTypeValue ) 
{
    return !kprCIsExplicit( procedureTypeValue );
}

// ///////////////////////////////////////////////////////////////////////////////
// //
// // Output container class
// //

#endif /* korCOutput_h */
