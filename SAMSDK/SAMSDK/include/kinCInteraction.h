/*   -*- mode: c++ -*-   */
#ifndef kinCInteraction_h
#define kinCInteraction_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kinCInteraction.h
//
// Description:  Interaction base class definitions.  The base classes for both
//               the propagating and non-propagating portions of the
//               interaction are defined here.
//

// Includes

// Begin local includes
#include <kinCSymConst.h>
#include <kprCPropagatingContainer.h>
#include <kprCPropagatingState.h>
#include <kprCUtils.h>
#include <idbUtils.h>
#include <typTypeTag.h>
#include <rgnCRegionList.h>

#include <cowArrayCOW.h>
#include <cowListString.h>

#include <clsUid.h>
#include <clsIntCOW.h>

#include <mdlPropagationStatus.h>

// Forward declarations

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;
class kprCProcedure;

// Class definition of the propagating portion of a interaction common to all

class kinCInteractionState
{
protected:

    kinCInteractionState();

public:

    virtual ~kinCInteractionState();
    virtual kinCInteractionState* Copy() const = 0;

    // Services

    virtual void AssertValid() const;     // Consistency checking here too
    virtual bool IsApplicable(const kprCProcedure&) const;
    virtual void AssertApplicable(const kprCProcedure&) const;
    virtual void Modify(const kinCInteractionState&);
    virtual void Propagate();
    virtual void Zero();
    virtual bool IsModified() const;

    // Class data members

    bool deactivate;

    // Static class data members

    static const char* interactionStateCmd();

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    kinCInteractionState* DeepCopy() const
    {
        return (kinCInteractionState*)DDBDeepCopyPtr(this, DynTypeId());
    }

    virtual void ChangeProcedureType(typTypeTag procType);

    // DDB persistence
    kinCInteractionState(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};

// COW and LIST declaration

COWARRAYCOW2_DECL(kinCInteractionState, cowVirtual);
KPRCPROPAGATING_STATE_DECL(kinCInteractionState, kinCStateQuad);


///////////////////////////////////////////////////////////////////////////////
//
// Base class for interaction
//

typedef kprCPropagatingState<kinCInteractionState> kinCPropagatingState;
typedef cowArrayCOW<kinCInteractionState, cowVirtual<kinCInteractionState> > kinCInteractionStateCOW;

class kinCInteraction
{
    friend class kprCPropagatingContainer<kinCInteraction>;

public:

    kinCInteraction();
    virtual ~kinCInteraction();
    virtual kinCInteraction* Copy() const = 0;

    // Query

    virtual kinCCategoryEnm Category() const = 0;
    virtual void AssertValid() const;         // Consistency checking
    virtual void AssertValid(const QString& firstGeneralStep) const;

    virtual mdlPropagationStatusEnm
        GetPropStatus(const QString& stepName) const;
    virtual mdlListPropagationStatusEnm History() const;

    virtual QString CreateStepName() const;

    bool IsModified(const QString& stepName) const;

    cowList<kinCStateQuad>& GetStates() { return states; }
    const cowList<kinCStateQuad>& ConstGetStates() const { return states; }

    virtual QString InteractionProperty(const QString& stepName) const;
    // returns empty string if there is no prop

// Map methods for states

    virtual bool Remove(const QString& stepName);
    virtual bool Insert(const QString& step, const kinCInteractionState&);
    virtual bool IsMember(const QString& stepName) const;

    // Methods

    virtual void Deactivate(const QString& stepName);
    virtual void Move(const QString& fromStep, const QString& toStep);
    virtual void Reset(const QString& stepName);
    virtual void ReplaceStep(const QString& stepName);
    virtual void Suppress(bool fromStepSuppression = false, bool allowStepFlagReset = false);
    virtual void Resume(bool fromStepResume = false);

    virtual rgnCRegionList Regions(rgnCRegionType) const;
    virtual rgnCRegionList ConstGetContactNodeSets() const;
    virtual cowListString Amplitudes() const;
    virtual bool UsesField(QString& fieldNameInUse) const;
    virtual bool UsesField() const;

    bool IsSuppressed() const { return suppressionState != kprC_RESUMED; }
    kprCSuppressionEnm GetSuppressionState() const { return suppressionState; }

    virtual void ChangeProcedureType(typTypeTag procType);

    // Static class data members

    static const char* interactionCmd();
    static const char* interactionRepositoryCmd();
    static const char* nameCmd();
    static const char* createStepNameCmd();
    static const char* stepNameCmd();
    static const char* categoryCmd();
    static const char* statusCmd();
    static const char* historyCmd();
    static const char* deactivateCmd();
    static const char* setParametersCmd();
    static const char* modifyParametersCmd();
    static const char* resetCmd();
    static const char* moveCmd();
    static const char* fromStepNameCmd();
    static const char* toStepNameCmd();
    static const char* copyConstructorCmd();
    static const char* suppressedCmd();
    static const char* suppressCmd();
    static const char* resumeCmd();
    static const char* upgradeInteractionMDBCmd();
    static const char* fieldNameCmd();
    static const char* distributionTypeCmd();

    // Data members common to all interactions
    kprCSuppressionEnm suppressionState;
    QString fieldName;

    // Helper functions

    kinCStateQuad& GetStateQuad(const QString& stepName);
    const kinCStateQuad& ConstGetStateQuad(const QString& stepName) const;

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    kinCInteraction* DeepCopy() const
    {
        return (kinCInteraction*)DDBDeepCopyPtr(this, DynTypeId());
    }


    void UpdateStates(); // DO NOT USE, see note in .C file

    virtual bool ValidInStep(int procType,
        bool canUseBaseState,
        bool missingAnalysisStep,
        int generalAnalysisProcType) const;


    virtual bool ValidInStep(const kprCStep& aProc,
        bool canUseBaseState = true,
        bool missingAnalysisStep = false,
        int generalAnalysisProcType = 0) const;

    // This should really be named ValidAnalysisStep
    virtual bool ValidInStepButRelaxCheckOnInitial(int procType,
        bool canUseBaseState = true) const;

    // This method probably repeats the logic contained
    // in kinCutils and may need to be removed.  It was created as a result
    // of consolidating various procedure-based rules.
    virtual bool ValidInPerturbationStep(int procType,
        bool canUseBaseState = true) const = 0;

    virtual mdlPropagationStatusEnm CheckForNonPropagation(
        mdlPropagationStatusEnm& stts) const {
        return stts;
    }

    // Propagation Utilitiy Functions
    static bool ProcIsModal(const int& procType);
    static bool IsActive(mdlPropagationStatusEnm);
    static bool IsValueComputed(mdlPropagationStatusEnm);
    static bool IsModified(mdlPropagationStatusEnm);
    static bool IsBuiltIn(mdlPropagationStatusEnm);
    static bool IsPropagated(mdlPropagationStatusEnm);
    static bool IsIllegalMove(mdlPropagationStatusEnm);
    virtual bool IsEditable(const QString& stepName) const;
    virtual const QString GetEditableStepName(const QString& stepName) const;


    // DDB persistence
    kinCInteraction(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    void CheckStep(const QString& stepName) const;
    bool HasStep(const QString& stepName) const;


protected:
    // Propagation related methods
    typedef enum
    {
        INVALID_STEP, 
        ALREADY_DEACTIVATED, 
        CANNOT_DEACTIVATE_BASE, 
        UNKNOWN_STATUS, 
        INVALID_STATE
    } kprCPropErrorEnum;

    virtual cowList<kinCPropagatingState> ConstGetComputedStates() const;
    virtual void PropagateGenAnalysisObject(cowList<kinCPropagatingState>& computedStates) const;
    virtual void PropagatePerturbationObject(cowList<kinCPropagatingState>& computedStates) const;
    virtual void Perturb(typTypeTag procedureType, bool& perturbation, kinCInteractionStateCOW& eoState,
        mdlPropagationStatusEnm& status, kinCInteractionStateCOW& lastGeneral,
        mdlPropagationStatusEnm& lastGeneralStatus, kinCInteractionStateCOW& initState,
        bool& lastFreqDeactivated) const;
    virtual void Propagate(bool& perturbation, kinCInteractionStateCOW& eoState,
        mdlPropagationStatusEnm& status, kinCInteractionStateCOW& lastGeneral,
        mdlPropagationStatusEnm& lastGeneralStatus) const;
    virtual void Modify(const kinCPropagatingState&, bool& perturbation, bool& created,
        kinCInteractionStateCOW& eoState, mdlPropagationStatusEnm& status,
        kinCInteractionStateCOW& initState, bool& lastFreqDeactivated) const;
    virtual void Deactivate(typTypeTag procedureType, kinCInteractionStateCOW& eoState,
        mdlPropagationStatusEnm& status) const;
    void ErrorHandler(const kprCPropErrorEnum) const;
private:
    void DeactivateBaseState(typTypeTag procedureType) const;
    mdlPropagationStatusEnm GetInvalidStatus(typTypeTag procedureType) const;

    bool CheckFrequency(const int) const;

    // For updating list of state quads
    virtual void Initialize(const kprCStepNameProcedurePairList&);
    virtual void InsertStep(int pos, const kprCStepNameProcedurePair&);
    virtual void RemoveStep(const QString& name);
    virtual void RenameStep(const QString& oName, const QString& nName);

    virtual void InitializeStateValues(const kprCStepNameProcedurePairList&);

    // Synchronize states with steps

    virtual void Sync();

    // State information

    //cowList<kinCStateQuad> states;
    kinCStateQuadList states;

    clsUid m_ClsUid;
};

// Macros

COWARRAYCOW2_DECL(kinCInteraction, cowVirtual);


#endif /* kinCInteraction_h */