/*   -*- mode: c++ -*-   */
#ifndef kprKModelFragment_h
#define kprKModelFragment_h

#include <basModelFragment.h>
#include <rgnCRegion.h>

/*
#include <kprC_AdptMeshCons.h>
#include <kprK_AdptMeshConsIntObj.h>
#include <kprC_ContactControls.h>
#include <kprC_DiagnosticPrint.h>
#include <kprC_Restart.h>
#include <kprC_Monitor.h>
*/
#include <kprCStep.h>
#include <QStringList>

#include <kprKStepContainerShortcut.h>


// Forward declarations

class kprCStepContainer;
class kprCAnalysisStep;

// Class definition

class kprKModelFragment : public basModelFragment
{
public:

    kprKModelFragment();
    ~kprKModelFragment();
    kprKModelFragment(const kprKModelFragment&);

    virtual omuPrimitive* Copy() const;

    // Step constructor functions attached to the model

    omuPrimitive* InitialStep(omuArguments&);

    omuPrimitive* AnnealStep(omuArguments&);
    omuPrimitive* BuckleStep(omuArguments&);
    omuPrimitive* CoupledTempDisplacementStep(omuArguments&);
    omuPrimitive* TempDisplacementDynamicsStep(omuArguments&);
    omuPrimitive* CoupledThermalElectricStep(omuArguments&);
    omuPrimitive* DirectCyclicStep(omuArguments&);
    omuPrimitive* ExplicitDynamicsStep(omuArguments&);
    omuPrimitive* FrequencyStep(omuArguments&);
    omuPrimitive* ComplexFrequencyStep(omuArguments&);
    omuPrimitive* FlowStep(omuArguments&);
    omuPrimitive* GeostaticStep(omuArguments&);
    omuPrimitive* HeatTransferStep(omuArguments&);
    omuPrimitive* ImplicitDynamicsStep(omuArguments&);
    omuPrimitive* MassDiffusionStep(omuArguments&);
    omuPrimitive* ModalDynamicsStep(omuArguments&);
    omuPrimitive* RandomResponseStep(omuArguments&);
    omuPrimitive* ResponseSpectrumStep(omuArguments&);
    omuPrimitive* SoilsStep(omuArguments&);
    omuPrimitive* StaticStep(omuArguments&);
    omuPrimitive* StaticLinearPerturbationStep(omuArguments&);
    omuPrimitive* StaticRiksStep(omuArguments&);
    omuPrimitive* SteadyStateDirectStep(omuArguments&);
    omuPrimitive* SteadyStateSubspaceStep(omuArguments&);
    omuPrimitive* SteadyStateModalStep(omuArguments&);
    omuPrimitive* SubspaceDynamicsStep(omuArguments&);
    omuPrimitive* ViscoStep(omuArguments&);
	omuPrimitive* AcousticBemStep(omuArguments&);
	omuPrimitive* DynamicDAAStep(omuArguments&);
	omuPrimitive* DDAMStep(omuArguments&);


    omuPrimitive* TimePoint(omuArguments&);
    omuPrimitive* GetTimePoints() const;

    // Adaptive mesh constraints
    omuPrimitive* GetAdptMeshConss() const;
    omuPrimitive* CopyAdptMeshCons(omuArguments&);
    omuPrimitive* DispAdptMeshCons(omuArguments&);
    omuPrimitive* VelAdptMeshCons(omuArguments&);

    // Retrieve the model container's members

    omuPrimitive* GetSteps() const;

    // Function for step copy constructor

    omuPrimitive* CopyStep(omuArguments&);

    // inheritted method to modify command path to trigger query
    virtual QString CommandPath(
        const QString&,
        const QString&,
        omuArguments&) const;

    // Determine whether the region has more than one vertex
    bool ReadNodeRegion(omuArguments&,
        basMdb&,
        rgnCRegion&,
        bool);
    bool CheckValidNodeRegion(bool,
        omuArguments&,
        basMdb&,
        rgnCRegion&,
        bool);

    void MoveMonitor(const QString& previous,
        kprCAnalysisStep& target,
        kprCStepContainer& steps);

    // Methods for step replacement
    bool ReadMaintainAttributes(omuArguments&);

protected:

    // Helper functions

    void SetMethodsMembers();

    
    kprCStep::NlgeomEnm DefaultNlgeom(kprCStep::NlgeomEnm, const kprCStepContainer&, const QString&) const;
    void CreateDefaultOutput(const QString&, uint);
    
    // Handle special case of step overwrite
    void ClearPropagatingAttributes(basMdb&, const QString& stepName);

    // Methods for converting attributes from existing step to new step
    QString ConvertNonPropagatingAttributes(basMdb&, const QString& previous,
        const QString& stepName, kprCAnalysisStep&);
    void ConvertPropagatingAttributes(basMdb&, const QString& previous,
        const QString& stepName, kprCAnalysisStep&);
    /* todo
    void ConvertAdaptiveMeshDomain(kprCAnalysisStep&, const kprCAnalysisStep&);
    void ConvertContactControls(kprCAnalysisStep&, const kprCAnalysisStep&);
    void ConvertDiagnosticPrint(kprCAnalysisStep&, const kprCAnalysisStep&);
    void ConvertMonitor(kprCAnalysisStep&, const kprCAnalysisStep&);
    void ConvertRestart(kprCAnalysisStep&, const kprCAnalysisStep&);
    void ConvertSolutionControls(kprCAnalysisStep&, const kprCAnalysisStep&);
    void ConvertSolverControls(kprCAnalysisStep&, const kprCAnalysisStep&);
    QString ConvertLoadCases(kprCAnalysisStep&, const kprCAnalysisStep&);

    QString DeleteDanglingLoadCases(basMdb&, const QString& stepName, kprCAnalysisStep&);
    QString DeleteDanglingContactControls(basMdb&, const QString& stepName, kprCAnalysisStep&);
    void ConvertInteractions(basMdb&, const QString& stepName, kprCAnalysisStep&);
    void ConvertFieldOutput(basMdb&, const QString& stepName, kprCAnalysisStep&);
    void ConvertHistoryOutput(basMdb&, const QString& stepName, kprCAnalysisStep&);
    void ConvertLoads(basMdb&, const QString& stepName, kprCAnalysisStep&);
    void ConvertBoundaryConditions(basMdb&, const QString& stepName, kprCAnalysisStep&);
    void ConvertFields(basMdb&, const QString& stepName, kprCAnalysisStep&);
    void ConvertAdaptiveMeshConstraints(basMdb&, const QString& stepName, kprCAnalysisStep&);

    */
    void InsertStep(basMdb& mdb,
            kprKStepContainerInModelShortcut& stepsShortcut,
            kprCStepContainer& steps,
            kprCAnalysisStep& aStep,
            QString& stepName,
            const QString& previous,
            const bool& maintainAttributes);
    
    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

#endif  // #ifdef kprK_ModelFragment_h
