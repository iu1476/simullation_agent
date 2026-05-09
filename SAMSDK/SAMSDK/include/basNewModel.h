/* -*- mode: c++ -*- */
#ifndef basNewModel_h
#define basNewModel_h

// Forward Declarations

class basNewModel;
class basRepository;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
// Begin local includes

#include <mdlExtensionSubject.h>
#include <mdlModel.h>
#include <typTypeTag.h>
#include <basRepository.h>
#include <basExtensionTable.h>
#include <nexDynamicCast.h>
#include <cowListString.h>
#include <basModCounter.h>
#include <basFeatureOptions.h>
#include <clsUid.h>

// Class definitions

typedef void (*basRewireCB )(basNewModel &,const QString &);
typedef void (*basfileNewCB )();
typedef void (*basfileSaveCB)();
MDLEXTENSIONSUBJECT_DECL(basNewModel,basExtensionTable, basModelExtension);

class basNewModel: public basModelExtension
{
public:

    basNewModel();
    basNewModel(int);
    
    int modelType;

    static const char* amplitudeCmd();
    static const char* filterCmd();
    static const char* assyCmd();
    static const char* bcCmd();
    static const char* dassyCmd();
    static const char* loadCmd();
    static const char* fieldOutputRequestCmd();
    static const char* historyOutputRequestCmd();
    static const char* adaptiveMeshConstraintCmd();
    static const char* fieldCmd(); // the predefined variety....
    static const char* materialCmd();
    static const char* calibrationCmd();
    static const char* initialConditionCmd();
    static const char* interactionCmd();
    static const char* interactionPropertyCmd();
    static const char* partCmd();
    static const char* sketchCmd();
    static const char* stepCmd();
    static const char* sectionCmd();
    static const char* profileCmd();
    static const char* adaptiveMeshControlCmd();
    static const char* keywordBlockCmd();
    static const char* constraintCmd();
    static const char* timePointCmd();
    static const char* surfacePropertyCmd();
    static const char* connectorCmd();
    static const char* contactControlCmd();
    static const char* contactInitializationCmd();
    static const char* integratedOutputSectionCmd();
    static const char* remeshingRuleCmd();
    static const char* analyticalFieldCmd();
    static const char* inputFileBlockCmd();
    static const char* discreteFieldsCmd();

    static void RegisterAmplitudeContainer(const mdlExtension& amplitudes) {
	basModelExtension::RegisterExtension(
	    amplitudeCmd(), amplitudes);
    }
    static void UnRegisterAmplitudeContainer() {
	basModelExtension::UnRegisterExtension(amplitudeCmd());
    }

    static void RegisterFilterContainer(const mdlExtension& filters) {
	basModelExtension::RegisterExtension(
	    filterCmd(), filters);
    }
    static void UnRegisterFilterContainer() {
	basModelExtension::UnRegisterExtension(filterCmd());
    }

    static void RegisterAssembly(const mdlExtension &assy) {
	basModelExtension::RegisterExtension(assyCmd(),assy);
    }
    static void UnRegisterAssembly() {
	basModelExtension::UnRegisterExtension(assyCmd());
    }

    static void RegisterBCContainer(const mdlExtension& bcs) {
	basModelExtension::RegisterExtension(bcCmd(), bcs);
    }
    static void UnRegisterBCContainer() {
	basModelExtension::UnRegisterExtension(bcCmd());
    }

    static void RegisterDAssembly(const mdlExtension &dassy) {
	basModelExtension::RegisterExtension(dassyCmd(),dassy);
    }
    static void UnRegisterDAssembly() {
	basModelExtension::UnRegisterExtension(dassyCmd());
    }

    static void RegisterLoadContainer(const mdlExtension& loads) {
	basModelExtension::RegisterExtension(
	    loadCmd(), loads);
    }
    static void UnRegisterLoadContainer() {
	basModelExtension::UnRegisterExtension(loadCmd());
    }

    static void RegisterAdaptiveMeshConstraintContainer(const mdlExtension& amc) {
	basModelExtension::RegisterExtension(adaptiveMeshConstraintCmd(), amc);
    }
    static void UnRegisterAdaptiveMeshConstraintContainer() {
	basModelExtension::UnRegisterExtension(adaptiveMeshConstraintCmd());
    }
    static void RegisterFieldOutputContainer(const mdlExtension& field) {
	basModelExtension::RegisterExtension(fieldOutputRequestCmd(), field);
    }
    static void UnRegisterFieldOutputContainer() {
	basModelExtension::UnRegisterExtension(fieldOutputRequestCmd());
    }

    static void RegisterHistoryOutputContainer(const mdlExtension& history) {
	basModelExtension::RegisterExtension(historyOutputRequestCmd(), history);
    }
    static void UnRegisterHistoryOutputContainer() {
	basModelExtension::UnRegisterExtension(historyOutputRequestCmd());
    }

    static void RegisterFieldContainer(const mdlExtension& fields) {
	basModelExtension::RegisterExtension(
	    fieldCmd(), fields);
    }
    static void UnRegisterFieldContainer() {
	basModelExtension::UnRegisterExtension(fieldCmd());
    }

    static void RegisterMaterialContainer(const mdlExtension& materials) {
	basModelExtension::RegisterExtension(
	    materialCmd(), materials);
    }
    static void UnRegisterMaterialContainer() {
	basModelExtension::UnRegisterExtension(materialCmd());
    }

    static void RegisterCalibrationContainer(const mdlExtension& calibrations) {
	basModelExtension::RegisterExtension(
			calibrationCmd(), calibrations);
    }
    static void UnRegisterCalibrationContainer() {
	basModelExtension::UnRegisterExtension(calibrationCmd());
    }

    static void RegisterInitialConditionContainer(const mdlExtension& ics) {
	basModelExtension::RegisterExtension(
	    initialConditionCmd(), ics);
    }
    static void UnRegisterInitialConditionContainer() {
	basModelExtension::UnRegisterExtension(initialConditionCmd());
    }

    static void RegisterInteractionContainer(const mdlExtension& inters){
	basModelExtension::RegisterExtension(
	    interactionCmd(), inters);
    }
    static void UnRegisterInteractionContainer() {
	basModelExtension::UnRegisterExtension(interactionCmd());
    }

    static void RegisterInteractionPropertyContainer(const mdlExtension& ips){
	basModelExtension::RegisterExtension(
	    interactionPropertyCmd(), ips);
    }
    static void UnRegisterInteractionPropertyContainer() {
	basModelExtension::UnRegisterExtension(interactionPropertyCmd());
    }

    static void RegisterPart(const mdlRepository &rep) {
	basModelExtension::RegisterExtension(partCmd(),rep);
    }
    static void UnRegisterPart() {
	basModelExtension::UnRegisterExtension(partCmd());
    }

    static void RegisterSketch(const mdlRepository &rep) {
	basModelExtension::RegisterExtension(sketchCmd(),rep);
    }
    static void UnRegisterSketch() {
	basModelExtension::UnRegisterExtension(sketchCmd());
    }

    static void RegisterStepContainer(const mdlExtension& steps) {
	basModelExtension::RegisterExtension(stepCmd(), steps);
    }
    static void UnRegisterStepContainer() {
	basModelExtension::UnRegisterExtension(stepCmd());
    }

    static void RegisterSectionContainer(const mdlExtension& sections) {
	basModelExtension::RegisterExtension(
	    sectionCmd(), sections);
    }
    static void UnRegisterSectionContainer() {
	basModelExtension::UnRegisterExtension(sectionCmd());
    }

    static void RegisterBeamProfileContainer(const mdlExtension& profiles) {
	basModelExtension::RegisterExtension(
	    profileCmd(), profiles);
    }
    static void UnRegisterBeamProfileContainer() {
	basModelExtension::UnRegisterExtension(profileCmd());
    }

    static void RegisterAdaptiveMeshControlContainer(
        const mdlExtension& adaptiveMeshControl) {
	basModelExtension::RegisterExtension(
	    adaptiveMeshControlCmd(), adaptiveMeshControl);
    }
    static void UnRegisterAdaptiveMeshControlContainer() {
	basModelExtension::UnRegisterExtension(adaptiveMeshControlCmd());
    }
    static void RegisterIntegratedOutputSectionContainer(
        const mdlExtension& integratedOutputSection) {
	basModelExtension::RegisterExtension(
	    integratedOutputSectionCmd(), integratedOutputSection);
    }
    static void UnRegisterIntegratedOutputSectionContainer() {
	basModelExtension::UnRegisterExtension(integratedOutputSectionCmd());
    }
    static void RegisterKeywordBlock(const mdlExtension &keywordBlock) {
	basModelExtension::RegisterExtension(keywordBlockCmd(),keywordBlock);
    }
    static void UnRegisterKeywordBlock() {
	basModelExtension::UnRegisterExtension(keywordBlockCmd());
    }
    static void RegisterConstraintContainer(const mdlExtension &constraints) {
	basModelExtension::RegisterExtension(constraintCmd(), constraints);
    }
    static void UnRegisterConstraintContainer() {
	basModelExtension::UnRegisterExtension(constraintCmd());
    }
    static void RegisterTimePointContainer(const mdlExtension &timePoints) {
	basModelExtension::RegisterExtension(timePointCmd(), timePoints);
    }
    static void UnRegisterTimePointContainer() {
	basModelExtension::UnRegisterExtension(timePointCmd());
    }
    static void RegisterSurfacePropertyContainer(const mdlExtension &constraints) {
	basModelExtension::RegisterExtension(surfacePropertyCmd(), constraints);
    }
    static void UnRegisterSurfacePropertyContainer() {
	basModelExtension::UnRegisterExtension(surfacePropertyCmd());
    }
    static void RegisterConnectorContainer(const mdlExtension &conn) {
	basModelExtension::RegisterExtension(connectorCmd(), conn);
    }
    static void UnRegisterConnectorContainer() {
	basModelExtension::UnRegisterExtension(connectorCmd());
    }
    static void RegisterContactControlContainer(const mdlExtension& ctrls) {
	basModelExtension::RegisterExtension(
	    contactControlCmd(), ctrls);
    }
    static void UnRegisterContactControlContainer() {
	basModelExtension::UnRegisterExtension(contactControlCmd());
    }
    static void RegisterContactInitContainer(const mdlExtension& cInits) {
	basModelExtension::RegisterExtension(
	    contactInitializationCmd(), cInits);
    }
    static void UnRegisterContactInitContainer() {
	basModelExtension::UnRegisterExtension(contactInitializationCmd());
    }
    static void RegisterRemeshingRuleContainer(const mdlExtension &rules)
        { basModelExtension::RegisterExtension( remeshingRuleCmd(), rules); }

    static void UnregisterRemeshingRuleContainer()
        { basModelExtension::UnRegisterExtension(remeshingRuleCmd()); }

    static void RegisterAnalyticalFieldContainer(const mdlExtension &rules)
        { basModelExtension::RegisterExtension( analyticalFieldCmd(), rules); }

    static void UnregisterAnalyticalFieldContainer()
        { basModelExtension::UnRegisterExtension(analyticalFieldCmd()); }

    static void RegisterInputFileBlockContainer(const mdlExtension& inputFileBlocks)
        { basModelExtension::RegisterExtension(
    	    inputFileBlockCmd(), inputFileBlocks); }
    	    
    static void UnregisterInputFileBlockContainer()
        { basModelExtension::UnRegisterExtension(inputFileBlockCmd()); }

    static void RegisterDiscreteFieldContainer(const mdlExtension& discreteFields)
        { basModelExtension::RegisterExtension(
    	    discreteFieldsCmd(), discreteFields); }
    	    
    static void UnregisterDiscreteFieldContainer()
        { basModelExtension::UnRegisterExtension(discreteFieldsCmd()); }

    //
    // Re-Wire Callback interface. Each extension that is registered with
    // the model may provide a callback that is called to re-wire the
    // relationships below the model. This interface was designed for the
    // initial implementation of the multiple models project that required
    // re-wiring of the bdo ids and page numbers.
    //
    // This interface requires the use of the extension mechanism and
    // asserts that an extension of the same name has been registers.
    // Therefore the extension must be registered before the callback is
    // registered
    //
    static void RegisterRewireCallback(const QString &extName, basRewireCB);
    static void UnRegisterRewireCallback(const QString &extName);
    static void RegisterFileNewCallback(const QString &extName, basfileNewCB);
    static void UnRegisterFileNewCallback(const QString &extName);
    static void RegisterFileSaveCallback(const QString &extName, basfileSaveCB);
    static void UnRegisterFileSaveCallback(const QString &extName);

    static void CallFileNewCB(); // call all the FileNew Callbacks
    static void CallFileSaveCB(); // call all the FileSave Callbacks
    void Rewire(const QString &modelName); // call all the rewire callbacks.
    void RewireMissingExtensions(const QString &modelName);
    // call all the rewire callbacks for any extensions for which instances
    // do not exist in the model
    void RewireExtension(const QString &ext,const QString &modelName);
    // rewire a particulare extension.

//
// Member functions
//
    inline mdlRepository&       GetBCs();
    inline const mdlRepository& ConstGetBCs() const;

    inline mdlRepository&       GetLoads();
    inline const mdlRepository& ConstGetLoads() const;

    inline mdlRepository&       GetAdaptiveMeshConstraints();
    inline const mdlRepository& ConstGetAdaptiveMeshConstraints() const;

    inline mdlRepository&       GetFieldOutputs();
    inline const mdlRepository& ConstGetFieldOutputs() const;

    inline mdlRepository&       GetHistoryOutputs();
    inline const mdlRepository& ConstGetHistoryOutputs() const;

    inline mdlRepository&       GetFields();
    inline const mdlRepository& ConstGetFields() const;

    inline mdlRepository&       GetMaterials();
    inline const mdlRepository& ConstGetMaterials() const;
    
    inline mdlRepository&       GetCalibrations();
    inline const mdlRepository& ConstGetCalibrations() const;

    inline mdlRepository&       GetInitialConditions();
    inline const mdlRepository& ConstGetInitialConditions() const;

    inline mdlRepository&       GetInteractions();
    inline const mdlRepository& ConstGetInteractions() const;

    inline mdlRepository&       GetInteractionProperties();
    inline const mdlRepository& ConstGetInteractionProperties() const;

    inline mdlRepository&       GetSections();
    inline const mdlRepository& ConstGetSections() const;

    inline mdlRepository&       GetBeamProfiles();
    inline const mdlRepository& ConstGetBeamProfiles() const;

    inline mdlRepository&       GetAdaptiveMeshControl();
    inline const mdlRepository& ConstGetAdaptiveMeshControl() const;

    inline mdlRepository&       GetIntegratedOutputSections();
    inline const mdlRepository& ConstGetIntegratedOutputSections() const;

    inline mdlRepository&       GetSteps();
    inline const mdlRepository& ConstGetSteps() const;

    inline mdlRepository&       GetAmplitudes();
    inline const mdlRepository& ConstGetAmplitudes() const;

    inline mdlRepository&       GetFilters();
    inline const mdlRepository& ConstGetFilters() const;

    inline mdlRepository&       GetPart();
    inline const mdlRepository& ConstGetPart() const;

    inline mdlRepository&       GetSketch();
    inline const mdlRepository& ConstGetSketch() const;

    inline mdlRepository&       GetConstraints();
    inline const mdlRepository& ConstGetConstraints() const;

    inline mdlRepository&       GetTimePoints();
    inline const mdlRepository& ConstGetTimePoints() const;

    inline mdlRepository&       GetSurfaceProperties();
    inline const mdlRepository& ConstGetSurfaceProperties() const;

    inline mdlRepository&       GetConnectors();
    inline const mdlRepository& ConstGetConnectors() const;

    inline mdlExtension&       GetAssy();
    inline const mdlExtension& ConstGetAssy() const;

    inline mdlExtension&       GetDAssy();
    inline const mdlExtension& ConstGetDAssy() const;

    inline mdlExtension&       GetKeywordBlock();
    inline const mdlExtension& ConstGetKeywordBlock() const;

    inline mdlRepository&       GetContactControls();
    inline const mdlRepository& ConstGetContactControls() const;

    inline mdlRepository&       GetContactInitializations();
    inline const mdlRepository& ConstGetContactInitializations() const;

    inline mdlRepository&       GetRemeshingRules();
    inline const mdlRepository& ConstGetRemeshingRules() const;

    inline mdlRepository&       GetAnalyticalFields();
    inline const mdlRepository& ConstGetAnalyticalFields() const;

    inline mdlRepository&       GetInputFileBlocks();
    inline const mdlRepository& ConstGetInputFileBlocks() const;

    inline mdlRepository&       GetDiscreteFields();
    inline const mdlRepository& ConstGetDiscreteFields() const;

    inline double               ConstGetModCount() const;
    inline basNewModel&        SetModCount();

    inline basFeatureOptions& GetFeatureOptions(){return featureOptions;}
    inline const basFeatureOptions& ConstGetFeatureOptions() const
	{return featureOptions;}

    // This should not be a stack (temporary) object

    inline void SetBCs(const mdlRepository&);
    inline void SetLoads(const mdlRepository&);
    inline void SetAdaptiveMeshConstraints(const mdlRepository&);
    inline void SetFieldOutputs(const mdlRepository&);
    inline void SetHistoryOutputs(const mdlRepository&);
    inline void SetFields(const mdlRepository&);
    inline void SetMaterials(const mdlRepository&);
    inline void SetCalibrations(const mdlRepository&);
    inline void SetInitialConditions(const mdlRepository&);
    inline void SetInteractions(const mdlRepository&);
    inline void SetInteractionProperties(const mdlRepository&);
    inline void SetSections(const mdlRepository&);
    inline void SetBeamProfiles(const mdlRepository&);
    inline void SetConstraints(const mdlRepository&);
    inline void SetTimePoints(const mdlRepository&);
    inline void SetSurfaceProperties(const mdlRepository&);
    inline void SetConnectors(const mdlRepository&);
    inline void SetAdaptiveMeshControl(const mdlRepository&);
    inline void SetIntegratedOutputSection(const mdlRepository&);
    inline void SetSteps(const mdlRepository&);
    inline void SetAmplitudes(const mdlRepository&);
    inline void SetFilters(const mdlRepository&);
    inline void SetContactControls(const mdlRepository&);
    inline void SetContactInitializations(const mdlRepository&);
    inline void SetRemeshingRules(const mdlRepository&);
    inline void SetAnalyticalFields(const mdlRepository&);
    inline void SetInputFileBlocks(const mdlRepository&);    
    inline void SetDiscreteFields(const mdlRepository&);

    inline void SetSketch(const mdlRepository&);
    inline void SetPart(const mdlRepository&);
    inline void SetAssy(const mdlExtension&);
    inline void SetDAssy(const mdlExtension&);
    inline void SetKeywordBlock(const mdlExtension&);

    void AssertValid() const;

    /// export the Extension registration mechanism
    /// In the initialize function in the facility containing and extension
    /// This method should be called to register the extention.
    basModelExtension::RegisterExtension;

    // data members
    QString description;
    QString solverVersion;
    double absoluteZero;
    double stefanBoltzmann;
    double universalGas;
    mdlModel::FormulationEnm waveFormulation;
    QString restartJob; // empty job means the other restart attributes are NA
    QString restartStep;
    int restartIncrement;
    bool endRestartStep;
    QString globalJob; // empty job means the other submodel attributes are NA
    bool shellToSolid;

    basFeatureOptions featureOptions; // related to part/assembly features

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    /// export the initialize and finalize methods from the
    /// bas_ExtentionSubject. These methods should only be
    /// called from the bas_initialize function
    basModelExtension::Initialize;
    basModelExtension::Finalize;

private:

    // The objects in the model are all held as extensions by the
    // mdlExtensionSubject. See the member accessors above to see
    // the data members of the model class.

    // rewire information
    cowListString extensionsNeedRewire;

    // Marcelino needed this
    basModCounter  modCount;

    int modelID;

public:

    // Messaging/Database interface
    basNewModel(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};



//
// Inlines
//

inline mdlRepository& basNewModel::GetBCs()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(bcCmd()));
}

inline const mdlRepository& basNewModel::ConstGetBCs() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(bcCmd()));
}

inline void basNewModel::SetBCs(const mdlRepository& bcRes)
{
    basModelExtension::SetExtension(bcCmd(), bcRes);
}

inline mdlRepository& basNewModel::GetLoads()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(loadCmd()));
}

inline const mdlRepository& basNewModel::ConstGetLoads() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(loadCmd()));
}

inline void basNewModel::SetLoads(const mdlRepository& loadRes)
{
    basModelExtension::SetExtension(loadCmd(), loadRes);
}

inline mdlRepository& basNewModel::GetAdaptiveMeshConstraints()
{
    return dynamic_cast<mdlRepository&>(
	basModelExtension::GetExtension(adaptiveMeshConstraintCmd() ) );
}

inline const mdlRepository& basNewModel::ConstGetAdaptiveMeshConstraints() const
{
    return dynamic_cast<const mdlRepository&>(
	basModelExtension::ConstGetExtension(adaptiveMeshConstraintCmd() ) );
}

inline void basNewModel::SetAdaptiveMeshConstraints(const mdlRepository& aRes)
{
    basModelExtension::SetExtension( adaptiveMeshConstraintCmd(), aRes);
}

inline mdlRepository& basNewModel::GetFieldOutputs()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(fieldOutputRequestCmd() ) );
}

inline const mdlRepository& basNewModel::ConstGetFieldOutputs() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(fieldOutputRequestCmd() ) );
}

inline void basNewModel::SetFieldOutputs(const mdlRepository& fieldRes)
{
    basModelExtension::SetExtension( fieldOutputRequestCmd(), fieldRes);
}

inline mdlRepository& basNewModel::GetHistoryOutputs()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(historyOutputRequestCmd() ) );
}

inline const mdlRepository& basNewModel::ConstGetHistoryOutputs() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension( historyOutputRequestCmd() ) );
}

inline void basNewModel::SetHistoryOutputs(const mdlRepository& historyRes)
{
    basModelExtension::SetExtension( historyOutputRequestCmd(), historyRes );
}

inline mdlRepository& basNewModel::GetFields()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(fieldCmd()));
}

inline const mdlRepository& basNewModel::ConstGetFields() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(fieldCmd()));
}

inline void basNewModel::SetFields(const mdlRepository& fieldRes)
{
    basModelExtension::SetExtension(fieldCmd(), fieldRes);
}

inline mdlRepository& basNewModel::GetMaterials()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(materialCmd()));
}

inline const mdlRepository& basNewModel::ConstGetMaterials() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(materialCmd()));
}

inline void basNewModel::SetMaterials(const mdlRepository& matRes)
{
    basModelExtension::SetExtension(materialCmd(),matRes);
}

inline mdlRepository& basNewModel::GetCalibrations()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(calibrationCmd()));
}

inline const mdlRepository& basNewModel::ConstGetCalibrations() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(calibrationCmd()));
}

inline void basNewModel::SetCalibrations(const mdlRepository& matRes)
{
    basModelExtension::SetExtension(calibrationCmd(),matRes);
}

inline mdlRepository& basNewModel::GetInitialConditions()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(initialConditionCmd()));
}

inline const mdlRepository& basNewModel::ConstGetInitialConditions() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(initialConditionCmd()));
}

inline void basNewModel::SetInitialConditions(const mdlRepository& icRes)
{
    basModelExtension::SetExtension(initialConditionCmd(), icRes);
}

inline mdlRepository& basNewModel::GetInteractions()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(interactionCmd()));
}

inline const mdlRepository& basNewModel::ConstGetInteractions() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(interactionCmd()));
}

inline void basNewModel::SetInteractions(const mdlRepository& iRes)
{
    basModelExtension::SetExtension(interactionCmd(), iRes);
}

inline mdlRepository& basNewModel::GetInteractionProperties()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(interactionPropertyCmd()));
}

inline const mdlRepository& basNewModel::ConstGetInteractionProperties()const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(interactionPropertyCmd()));
}

inline void basNewModel::SetInteractionProperties(const mdlRepository& ipRes)
{
    basModelExtension::SetExtension(interactionPropertyCmd(), ipRes);
}

inline mdlRepository& basNewModel::GetAmplitudes()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(amplitudeCmd()));
}

inline const mdlRepository& basNewModel::ConstGetAmplitudes() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(amplitudeCmd()));
}

inline void basNewModel::SetAmplitudes(const mdlRepository& ampRes)
{
    basModelExtension::SetExtension(amplitudeCmd(), ampRes);
}

inline mdlRepository& basNewModel::GetFilters()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(filterCmd()));
}

inline const mdlRepository& basNewModel::ConstGetFilters() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(filterCmd()));
}

inline void basNewModel::SetFilters(const mdlRepository& ampRes)
{
    basModelExtension::SetExtension(filterCmd(), ampRes);
}

inline mdlRepository& basNewModel::GetSections()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(sectionCmd()));
}

inline const mdlRepository& basNewModel::ConstGetSections() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(sectionCmd()));
}

inline void basNewModel::SetSections(const mdlRepository& sectRes)
{
    basModelExtension::SetExtension(sectionCmd(),sectRes);
}

/* BEAM PROFILES */
inline mdlRepository& basNewModel::GetBeamProfiles()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(profileCmd()));
}
inline const mdlRepository& basNewModel::ConstGetBeamProfiles() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(profileCmd()));
}
inline void basNewModel::SetBeamProfiles(const mdlRepository& profRes)
{
    basModelExtension::SetExtension(profileCmd(),profRes);
}


inline mdlRepository& basNewModel::GetConstraints()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(constraintCmd()));
}

inline const mdlRepository& basNewModel::ConstGetConstraints() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(constraintCmd()));
}

inline void basNewModel::SetConstraints(const mdlRepository& constRes)
{
    basModelExtension::SetExtension(constraintCmd(),constRes);
}

inline mdlRepository& basNewModel::GetTimePoints()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(timePointCmd()));
}

inline const mdlRepository& basNewModel::ConstGetTimePoints() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(timePointCmd()));
}

inline void basNewModel::SetTimePoints(const mdlRepository& constRes)
{
    basModelExtension::SetExtension(timePointCmd(),constRes);
}

inline mdlRepository& basNewModel::GetSurfaceProperties()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(surfacePropertyCmd()));
}

inline const mdlRepository& basNewModel::ConstGetSurfaceProperties() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(surfacePropertyCmd()));
}

inline void basNewModel::SetSurfaceProperties(const mdlRepository& constRes)
{
    basModelExtension::SetExtension(surfacePropertyCmd(),constRes);
}

inline mdlRepository& basNewModel::GetConnectors()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(connectorCmd()));
}

inline const mdlRepository& basNewModel::ConstGetConnectors() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(connectorCmd()));
}

inline void basNewModel::SetConnectors(const mdlRepository& connRes)
{
    basModelExtension::SetExtension(connectorCmd(), connRes);
}

//

inline mdlRepository& basNewModel::GetAdaptiveMeshControl()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(adaptiveMeshControlCmd()));
}

inline const mdlRepository& basNewModel::ConstGetAdaptiveMeshControl() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(adaptiveMeshControlCmd()));
}

inline void basNewModel::SetAdaptiveMeshControl(const mdlRepository& amcRes)
{
    basModelExtension::SetExtension(adaptiveMeshControlCmd(),amcRes);
}

inline mdlRepository& basNewModel::GetIntegratedOutputSections()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(integratedOutputSectionCmd()));
}

inline const mdlRepository& basNewModel::ConstGetIntegratedOutputSections() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(integratedOutputSectionCmd()));
}

inline void basNewModel::SetIntegratedOutputSection(const mdlRepository& amcRes)
{
    basModelExtension::SetExtension(integratedOutputSectionCmd(),amcRes);
}

inline mdlRepository& basNewModel::GetSteps()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(stepCmd()));
}

inline const mdlRepository& basNewModel::ConstGetSteps() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(stepCmd()));
}

inline void basNewModel::SetSteps(const mdlRepository& stepRes)
{
    basModelExtension::SetExtension(stepCmd(),stepRes);
}

// Part
inline mdlRepository& basNewModel::GetPart()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(partCmd()));
}

inline const mdlRepository& basNewModel::ConstGetPart() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(partCmd()));
}

inline void basNewModel::SetPart(const mdlRepository& partRes)
{
    basModelExtension::SetExtension(partCmd(),partRes);
}

// Sketch
inline mdlRepository& basNewModel::GetSketch()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(sketchCmd()));
}

inline const mdlRepository& basNewModel::ConstGetSketch() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(sketchCmd()));
}

inline void basNewModel::SetSketch(const mdlRepository& sketchRes)
{
    basModelExtension::SetExtension(sketchCmd(),sketchRes);
}

// Assy
inline mdlExtension& basNewModel::GetAssy()
{
    return dynamic_cast<mdlExtension&>(basModelExtension::GetExtension(assyCmd()));
}

inline const mdlExtension& basNewModel::ConstGetAssy() const
{
    return dynamic_cast<const mdlExtension&>(basModelExtension::ConstGetExtension(assyCmd()));
}

inline void basNewModel::SetAssy(const mdlExtension& assy)
{
    basModelExtension::SetExtension(assyCmd(),assy);
}

// DAssy
inline mdlExtension& basNewModel::GetDAssy()
{
    return dynamic_cast<mdlExtension&>(basModelExtension::GetExtension(dassyCmd()));
}

inline const mdlExtension& basNewModel::ConstGetDAssy() const
{
    return dynamic_cast<const mdlExtension&>(basModelExtension::ConstGetExtension(dassyCmd()));
}

inline void basNewModel::SetDAssy(const mdlExtension& dassy)
{
    basModelExtension::SetExtension(dassyCmd(),dassy);
}


//KeywordBlock
inline mdlExtension& basNewModel::GetKeywordBlock()
{
    return dynamic_cast<mdlExtension&>(basModelExtension::GetExtension(keywordBlockCmd()));
}

inline const mdlExtension& basNewModel::ConstGetKeywordBlock() const
{
    return dynamic_cast<const mdlExtension&>(basModelExtension::ConstGetExtension(keywordBlockCmd()));
}

inline void basNewModel::SetKeywordBlock(const mdlExtension& keywordBlock)
{
    basModelExtension::SetExtension(keywordBlockCmd(),keywordBlock);
}

// modification count
inline double basNewModel::ConstGetModCount() const
{
    return modCount.ConstGetModCount();
}

// called by ModelMap's Get()
inline basNewModel& basNewModel::SetModCount()
{
    modCount.UpdateModCount();
    return *this;
}

inline mdlRepository& basNewModel::GetContactControls()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(contactControlCmd()));
}

inline const mdlRepository& basNewModel::ConstGetContactControls() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(contactControlCmd()));
}

inline void basNewModel::SetContactControls(const mdlRepository& ctrlRes)
{
    basModelExtension::SetExtension(contactControlCmd(), ctrlRes);
}


inline mdlRepository& basNewModel::GetContactInitializations()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(contactInitializationCmd()));
}

inline const mdlRepository& basNewModel::ConstGetContactInitializations() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(contactInitializationCmd()));
}

inline void basNewModel::SetContactInitializations(const mdlRepository& cInits)
{
    basModelExtension::SetExtension(contactInitializationCmd(), cInits);
}


inline mdlRepository& basNewModel::GetRemeshingRules()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(remeshingRuleCmd() ) );
}

inline const mdlRepository& basNewModel::ConstGetRemeshingRules() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(remeshingRuleCmd() ) );
}

inline void basNewModel::SetRemeshingRules(const mdlRepository& rules)
{
    basModelExtension::SetExtension(remeshingRuleCmd(), rules);
}

inline mdlRepository& basNewModel::GetAnalyticalFields()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(analyticalFieldCmd() ) );
}

inline const mdlRepository& basNewModel::ConstGetAnalyticalFields() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(analyticalFieldCmd() ) );
}

inline void basNewModel::SetAnalyticalFields(const mdlRepository& fields)
{
    basModelExtension::SetExtension(analyticalFieldCmd(), fields);
}

inline mdlRepository& basNewModel::GetInputFileBlocks()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(inputFileBlockCmd()));
}

inline const mdlRepository& basNewModel::ConstGetInputFileBlocks() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(inputFileBlockCmd()));
}

inline void basNewModel::SetInputFileBlocks(const mdlRepository& inpBlk)
{
    basModelExtension::SetExtension(inputFileBlockCmd(), inpBlk);
}

inline mdlRepository& basNewModel::GetDiscreteFields()
{
    return dynamic_cast<mdlRepository&>(basModelExtension::GetExtension(discreteFieldsCmd()));
}

inline const mdlRepository& basNewModel::ConstGetDiscreteFields() const
{
    return dynamic_cast<const mdlRepository&>(basModelExtension::ConstGetExtension(discreteFieldsCmd()));
}

inline void basNewModel::SetDiscreteFields(const mdlRepository& df)
{
    basModelExtension::SetExtension(discreteFieldsCmd(), df);
}

#endif  // #ifdef bas_NewModel_h
