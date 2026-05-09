#ifndef kprCAnalysisStep_h
#define kprCAnalysisStep_h

// Begin local includes
#include <kprCStep.h>
#include <kprCRestart.h>

/* todo
#include <kprC_DiagnosticPrint.h>
#include <kprC_ContactControls.h>
#include <kprC_Monitor.h>
#include <kprC_Controls.h>
#include <kprC_LinearCtrl.h>
*/
#include <mdlRepository.h>

#include <cowList.h>

// Analysis step

class kprCAnalysisStep : public kprCStep
{
public:

    kprCAnalysisStep();
    virtual ~kprCAnalysisStep();

    // Methods
    virtual void Suppress();
    virtual void Resume();

    // Data members
    kprCRestartCOW restart;

    /* todo
    kprCMonitorCOW monitor;
    kprCDiagnosticPrintCOW diagnosticPrint;
    kprCListContactControls contactControls;

    mdlRepositoryCOW adaptiveMeshDomain;
    */
    
    mdlRepositoryCOW loadCases;
    /* todo
    kprCControlsCOW controls;
    kprCLinearCtrlCOW linearCtrl;
    */
    kprCStep::MatrixSolverEnm matrixSolver;
    kprCStep::MatrixStorageEnm matrixStorage;
    kprCStep::ConvertSDIEnm convertSDI;

    virtual bool AllowAdaptiveMeshDomains() const;
    virtual SolutionTechniqueEnm SolutionTechnique() const;

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    static const char* constructorCmd();
    static const char* previousCmd();
    static const char* procedureCmd();
    static const char* loadCmd();
    static const char* outputCmd();
    static const char* predefinedFieldCmd();
    static const char* fieldCmd();
    static const char* historyCmd();
    static const char* perturbationCmd();
    static const char* nonmechanicalCmd();
    static const char* explicitCmd();
    static const char* timePeriodCmd();
    static const char* responseCmd();
    static const char* matrixSolverCmd();
    static const char* matrixStorageCmd();
    static const char* convertSDICmd();
    static const char* nlgeomCmd();
    static const char* upgradeStepMDBCmd();

    inline kprCStep::MatrixSolverEnm matrixSolverDef() const;
    inline kprCStep::MatrixStorageEnm matrixStorageDef() const;
    inline kprCStep::ConvertSDIEnm convertSDIDef() const;

    static void* Ctor(clsReadVisitor& rv);
    kprCAnalysisStep(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};

inline kprCStep::MatrixSolverEnm kprCAnalysisStep::matrixSolverDef() const
{
    return kprCStep::DIRECT;
}

inline kprCStep::MatrixStorageEnm kprCAnalysisStep::matrixStorageDef() const
{
    return kprCStep::SOLVER_DEFAULT;
}

inline kprCStep::ConvertSDIEnm kprCAnalysisStep::convertSDIDef() const
{
    return kprCStep::CONVERT_SDI_PROPAGATED;
}

#endif
