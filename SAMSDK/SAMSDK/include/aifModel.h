/*   -*- mode: c++ -*-   */
#ifndef aifModel_h
#define aifModel_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifModel
//
// Description: Class containing required model data
//

// Includes

// Begin local includes

#include <akwModel.h>
#include <ptoKPartRepository.h>
#include <asoKAssemblyRepository.h>
// Forward Declarations
class basNewModel;

class aifModel : public akwModel
{
public:
    aifModel(const basNewModel& m, const QString& modelName);

    virtual const kadCAdptMeshCtrlCont& AdaptiveMeshControls() const;
    virtual const kprCTimePointCont& TimePoints() const;
    virtual const kamCAmplitudeContainer& Amplitudes() const;
    virtual const kbcCBCContainer& BCs() const;
    virtual const kbpCBeamProfileContainer& BeamProfiles() const;
    virtual const kcoCConstraintContainer& Constraints() const;
    virtual const kflCFilterContainer& Filters() const;
    virtual const kinCContactControlContainer& ContactControls() const;
    virtual const kinCContactInitContainer& Initializations() const;
    virtual const kinCIPContainer& InteractionProperties() const;
    virtual const kinCInteractionContainer& Interactions() const;
    virtual const kprCAdptMeshConsCont& AdaptiveMeshConstraints() const;
    virtual const kloCLoadContainer& Loads() const;
    virtual const kmaCMaterialContainer& Materials() const;
    virtual const korCFieldContainer& FieldOutputs() const;
    virtual const korCHistoryContainer& HistoryOutputs() const;
    virtual const korCIntegratedOutputSectionCont& IntegratedOutputSections() const;
    virtual const kpfCFieldContainer& Fields() const;
    virtual const kprCStepContainer& Steps() const;
    virtual const kseCSectionContainer& Sections() const;
    virtual const mdlRepository& SurfaceProperties() const;
    virtual const karCRemeshingRuleContainer& RemeshingRules() const;
    virtual const kfdCAnalyticalFieldContainer& AnalyticalFields() const;
    virtual const kfdCDiscreteFieldContainer& DiscreteFields() const;

    virtual double AbsoluteZero() const;
    virtual double StefanBoltzmann() const;
    virtual int ModelType() const;
    virtual mdlModel::FormulationEnm WaveFormulation() const;
    virtual QString RestartJob() const;
    virtual QString RestartStep() const;
    virtual int RestartIncrement() const;
    virtual bool EndRestartStep() const;
    virtual QString GlobalJob() const;
    virtual bool ShellToSolid() const;
    virtual QString Description() const;

    virtual akwModel* Copy() const;

    // Non virtual
    const ptoKPartRepository& Parts() const;
    const asoKAssemblyRepository& Assemblies() const;

private:

    const basNewModel& model;

};

#endif /* aifModel_h */