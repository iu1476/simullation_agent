/* -*- mode: c++ -*- */
#ifndef ddbDdbStep_h
#define ddbDdbStep_h

// Begin local includes
#include <kprCStepShortcut.h>
#include <ddrModelShortcut.h>
#include <ddbStateVariableEnums.h>
/*
#include <ddbHORequestState.h>
#include <ddbFORequestState.h>
#include <ddbAdaptiveMeshControl.h>
*/

#ifdef SAM_FOR_GCH
#include <climits>
#endif

// Forward declarations
class ddbLoadState;
class ddbBCState;
class ddbInteractionState;
class ddbMonitor;
class ddbRestart;
class ddbDiagnosticPrint;
class ddbContactControl;
class ddbControl;
class ddbSet;
class ddbPredefinedFieldState;
class ddbAdaptiveMeshDomain;
class ddbAdaptiveMeshDomainCont;
class ddbLoadCase;
class ddbLoadCaseContainer;
template <class Key, class Value> class cowMap;
typedef cowMap<QString, float> cowMapString2Float;
// Class definition


class ddbDdbStep
{
public:
    ddbDdbStep(
        const kprCStepShortcut& shortcut,
        const ddrModelShortcut& msc
    );

    int stepId() const;

    void setDescription(const QString& description);
    QString description() const;

    void setSolverInput(const QString& snippet);
    QString solverInput() const;

    enum DomainEnm { TIME, FREQUENCY, MODAL, ARC_LENGTH };
    ddbDdbStep::DomainEnm getDomain() const;
    bool isAnalisysStep() const;
    bool isNlgeom() const;
    float stepTime() const;
    bool isExplicit() const;
    bool isPerturbation() const;
    bool isChangeable() const;
    ddbProcedureTypeEnumeration getProcedureType() const;
    typTypeTag getKprProcedureType() const;

    ddbLoadState loadState(const QString& name) const;
    ddbBCState boundaryConditionState(const QString& name) const;
    ddbInteractionState interactionState(const QString& name) const;
    /*todo
    ddbFieldOutputRequestState fieldOutputRequestState( const QString& name ) const;
    ddbHistoryOutputRequestState historyOutputRequestState( const QString& name ) const;
    */
    ddbPredefinedFieldState fieldState(const QString& name) const;

    ddbMonitor Monitor(const ddbSet& node,
        int dof,
        int freq = 1);
    ddbMonitor monitor() const;

    ddbRestart Restart(int numberIntervals = 1,
        bool timeMarks = false,
        bool overlay = true,
        int freq = 1);
    ddbRestart restart() const;

    ddbDiagnosticPrint DiagnosticPrint(bool allke = true,
        bool criticalElement = true,
        bool dmass = false,
        bool etotal = true,
        bool contact = true,
        bool plasticity = true,
        bool residual = true,
        int frequency = 1,
        bool solve = false);

    ddbDiagnosticPrint diagnosticPrint() const;

    ddbControl control() const;

    ddbContactControl ContactControl(
        const QString& cpset,
        bool fastLocalTracking = true,
        int inc = INT_MAX,
        int warpCheckPeriod = 20,
        double warpCutOff = 20.0,
        double penaltyStiffness = 1.0
    );

    ddbContactControl contactControls(int i) const;

    int numContactControls() const;

    /* todo
    ddbAdaptiveMeshDomain AdaptiveMeshDomain(
        const ddbSet& region,
        ddbAdaptiveMeshControl controls = ddbAdaptiveMeshControl(),
        int frequency = 10,
        int initialMeshSweeps = 5,
        int meshSweeps = 1
    );
    */

    ddbAdaptiveMeshDomain adaptiveMeshDomains(const QString& name) const;

    ddbAdaptiveMeshDomainCont adaptiveMeshDomains() const;

    ddbLoadCase LoadCase(
        const QString& name,
        const cowMapString2Float& boundaryConditions,
        const cowMapString2Float& loads,
        bool includeActiveBaseStateBC
    );

    ddbLoadCase loadCases(const QString& name) const;
    ddbLoadCaseContainer loadCases() const;

    // Used for AFC
    const kprCAnalysisStep& analysisStep() const;

    kprCStepShortcut Shortcut() const { return shortcut; }

private:
    ddbProcedureTypeEnumeration mapProcedureType(
        const typTypeTag kprProcedureType
    ) const;

    kprCStepShortcut shortcut;
    ddrModelShortcut modelShortcut;
};


// Define class handler
COWCOW_DECL(ddbDdbStep);

#endif // ddbStep_h