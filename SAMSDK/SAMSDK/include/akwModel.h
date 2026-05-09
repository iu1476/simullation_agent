/*   -*- mode: c++ -*-   */
#ifndef akwModel_h
#define akwModel_h

#include <cowCOW.h>
#include <QString>
#include <mdlModel.h>

// Forward Declarations
class mdlRepository;


class kamCAmplitude;
class kbpCBeamProfile;
class kadCAdptMeshCtrl;
class kprCTimePoint;
class kcnCDerivComp;
class kcnCConstraint;
class kflCFilter;
class kinCContactControls;
class kinCContactInitialization;
class kinCInteractionProperty;
class kmaCMaterial;
class korCIntegratedOutputSection;
class kseCSection;
class karCRemeshingRule;
class kcoCConstraint;
class kfdCAnalyticalField;
class kfdCDiscreteField;

template <class A> class mdlMapString2ObjCow;
typedef mdlMapString2ObjCow<kamCAmplitude> kamCAmplitudeContainer;
typedef mdlMapString2ObjCow<kbpCBeamProfile> kbpCBeamProfileContainer;
typedef mdlMapString2ObjCow<kadCAdptMeshCtrl> kadCAdptMeshCtrlCont;
typedef mdlMapString2ObjCow<kprCTimePoint> kprCTimePointCont;
typedef mdlMapString2ObjCow<kcnCDerivComp> kcnCDerivCompContainer;
typedef mdlMapString2ObjCow<kcnCConstraint> kcnCConstraintContainer;
typedef mdlMapString2ObjCow<kflCFilter> kflCFilterContainer;
typedef mdlMapString2ObjCow<kinCContactControls> kinCContactControlContainer;
typedef mdlMapString2ObjCow<kinCContactInitialization> kinCContactInitContainer;
typedef mdlMapString2ObjCow<kinCInteractionProperty> kinCIPContainer;
typedef mdlMapString2ObjCow<kmaCMaterial> kmaCMaterialContainer;
typedef mdlMapString2ObjCow<korCIntegratedOutputSection> korCIntegratedOutputSectionCont;
typedef mdlMapString2ObjCow<kseCSection> kseCSectionContainer;
typedef mdlMapString2ObjCow<karCRemeshingRule> karCRemeshingRuleContainer;
typedef mdlMapString2ObjCow<kcoCConstraint> kcoCConstraintContainer;
typedef mdlMapString2ObjCow<kfdCAnalyticalField> kfdCAnalyticalFieldContainer;
typedef mdlMapString2ObjCow<kfdCDiscreteField> kfdCDiscreteFieldContainer;

class kbcCBC;
class kinCInteraction;
class kloCLoad;
class kprCAdptMeshCons;
class korCFieldOutput;
class korCHistoryOutput;
class kpfCField;

template <class A> class kprCPropagatingContainer;
typedef kprCPropagatingContainer<kbcCBC> kbcCBCContainer;
typedef kprCPropagatingContainer<kinCInteraction> kinCInteractionContainer;
typedef kprCPropagatingContainer<kloCLoad> kloCLoadContainer;
typedef kprCPropagatingContainer<kprCAdptMeshCons> kprCAdptMeshConsCont;
typedef kprCPropagatingContainer<korCFieldOutput> korCFieldContainer;
typedef kprCPropagatingContainer<korCHistoryOutput> korCHistoryContainer;
typedef kprCPropagatingContainer<kpfCField> kpfCFieldContainer;

class kprCStepContainer;

class akwModel
{
public:
    akwModel(const QString& modelName);
    virtual ~akwModel() {};
    virtual const kadCAdptMeshCtrlCont& AdaptiveMeshControls() const = 0;
    virtual const kprCTimePointCont& TimePoints() const = 0;
    virtual const kamCAmplitudeContainer& Amplitudes() const = 0;
    virtual const kbcCBCContainer& BCs() const = 0;
    virtual const kbpCBeamProfileContainer& BeamProfiles() const = 0;
    virtual const kcoCConstraintContainer& Constraints() const = 0;
    virtual const kflCFilterContainer& Filters() const = 0;
    virtual const kinCContactControlContainer& ContactControls() const = 0;
    virtual const kinCContactInitContainer& Initializations() const = 0;
    virtual const kinCIPContainer& InteractionProperties() const = 0;
    virtual const kinCInteractionContainer& Interactions() const = 0;
    virtual const kloCLoadContainer& Loads() const = 0;
    virtual const kprCAdptMeshConsCont& AdaptiveMeshConstraints() const = 0;
    virtual const kmaCMaterialContainer& Materials() const = 0;
    virtual const korCFieldContainer& FieldOutputs() const = 0;
    virtual const korCHistoryContainer& HistoryOutputs() const = 0;
    virtual const korCIntegratedOutputSectionCont& IntegratedOutputSections() const = 0;
    virtual const kpfCFieldContainer& Fields() const = 0;
    virtual const kprCStepContainer& Steps() const = 0;
    virtual const kseCSectionContainer& Sections() const = 0;
    virtual const mdlRepository& SurfaceProperties() const = 0;
    virtual const karCRemeshingRuleContainer &RemeshingRules() const = 0;
    virtual const kfdCAnalyticalFieldContainer &AnalyticalFields() const = 0;
    virtual const kfdCDiscreteFieldContainer& DiscreteFields() const = 0 ;

    virtual double AbsoluteZero() const = 0;
    virtual double StefanBoltzmann() const = 0;
    virtual int ModelType() const = 0;
    virtual mdlModel::FormulationEnm WaveFormulation() const = 0;
    virtual QString RestartJob() const =0;
    virtual QString RestartStep() const = 0;
    virtual int RestartIncrement() const = 0;
    virtual bool EndRestartStep() const = 0;
    virtual QString GlobalJob() const = 0;
    virtual bool ShellToSolid() const = 0;
    virtual QString Description() const = 0;

    virtual akwModel* Copy() const = 0;

    QString Name() const {return modelName;}
    QString InitialStepName() const { return initialStepName; }
    QString FirstAnalysisStepName() const {return firstAnalysisStepName; }
    QString FirstGeneralAnalysisStepName() const { return firstGeneralAnalysisStepName;}

protected:
    QString modelName;
    QString initialStepName;
    QString firstAnalysisStepName;
    QString firstGeneralAnalysisStepName;

};

COWCOW2_DECL(akwModel, cowVirtual);


#endif /* akwModel_h */
