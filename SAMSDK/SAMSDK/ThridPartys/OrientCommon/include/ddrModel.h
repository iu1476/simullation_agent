#ifndef ddrModel_h
#define ddrModel_h

// Begin local includes
#include <QString>
#include <cowArrayCOW.h>
#include <typTypeTag.h>
#include <clsUid.h>
#include <clsIntCOW.h>
#include <ddrExtensionTable.h>
#include <mdlExtensionSubject.h>
#include <mdlRepository.h>
#include <nexDynamicCast.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
class ddrModel;

MDLEXTENSIONSUBJECT_DECL(ddrModel, ddrExtensionTable, ddrModelExtension);

class ddrModel : public ddrModelExtension
{
public:
    ddrModel();
    ddrModel(const QString& fileName,
        const QString& modelName);
    virtual ~ddrModel();

    virtual ddrModel* Copy() const = 0;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    ddrModel(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    QString  FileName() const { return  fileName; }
    QString  ModelName() const { return  modelName; }

    static const char* materialCmd();
    static const char* sectionCmd();
    static const char* profileCmd();
    static const char* fieldCmd();
    static const char* fieldOutputRequestCmd();
    static const char* historyOutputRequestCmd();
    static const char* interactionCmd();
    static const char* interactionPropertyCmd();
    static const char* stepCmd();
    static const char* adaptiveMeshControlCmd();
    static const char* timePointCmd();
    static const char* adaptiveMeshConstraintCmd();
    static const char* integratedOutputSectionCmd();
    static const char* amplitudeCmd();
    static const char* filterCmd();
    static const char* contactControlCmd();
    static const char* contactInitializationCmd();
    static const char* bcCmd();
    static const char* loadCmd();
    static const char* constraintCmd();
    static const char* connectorCmd();

    static void RegisterMaterialContainer(const mdlExtension& materials) {
        ddrModelExtension::RegisterExtension(materialCmd(), materials);
    }
    static void UnRegisterMaterialContainer() {
        ddrModelExtension::UnRegisterExtension(materialCmd());
    }

    static void RegisterSectionContainer(const mdlExtension& sections) {
        ddrModelExtension::RegisterExtension(sectionCmd(), sections);
    }
    static void UnRegisterSectionContainer() {
        ddrModelExtension::UnRegisterExtension(sectionCmd());
    }

    static void RegisterBeamProfileContainer(const mdlExtension& profiles) {
        ddrModelExtension::RegisterExtension(profileCmd(), profiles);
    }
    static void UnRegisterBeamProfileContainer() {
        ddrModelExtension::UnRegisterExtension(profileCmd());
    }

    static void RegisterFieldContainer(const mdlExtension& fields) {
        ddrModelExtension::RegisterExtension(fieldCmd(), fields);
    }
    static void UnRegisterFieldContainer() {
        ddrModelExtension::UnRegisterExtension(fieldCmd());
    }

    static void RegisterFieldOutputContainer(const mdlExtension& foutput) {
        ddrModelExtension::RegisterExtension(fieldOutputRequestCmd(), foutput);
    }
    static void UnRegisterFieldOutputContainer() {
        ddrModelExtension::UnRegisterExtension(fieldOutputRequestCmd());
    }

    static void RegisterHistoryOutputContainer(const mdlExtension& houtput) {
        ddrModelExtension::RegisterExtension(historyOutputRequestCmd(), houtput);
    }
    static void UnRegisterHistoryOutputContainer() {
        ddrModelExtension::UnRegisterExtension(historyOutputRequestCmd());
    }

    static void RegisterInteractionContainer(const mdlExtension& interactions) {
        ddrModelExtension::RegisterExtension(interactionCmd(), interactions);
    }
    static void UnRegisterInteractionContainer() {
        ddrModelExtension::UnRegisterExtension(interactionCmd());
    }

    static void RegisterInteractionPropertyContainer(const mdlExtension& interactionProps) {
        ddrModelExtension::RegisterExtension(interactionPropertyCmd(), interactionProps);
    }
    static void UnRegisterInteractionPropertyContainer() {
        ddrModelExtension::UnRegisterExtension(interactionPropertyCmd());
    }

    static void RegisterStepContainer(const mdlExtension& steps) {
        ddrModelExtension::RegisterExtension(stepCmd(), steps);
    }
    static void UnRegisterStepContainer() {
        ddrModelExtension::UnRegisterExtension(stepCmd());
    }

    static void RegisterAdaptiveMeshControlContainer(const mdlExtension& amcs) {
        ddrModelExtension::RegisterExtension(adaptiveMeshControlCmd(), amcs);
    }
    static void UnRegisterAdaptiveMeshControlContainer() {
        ddrModelExtension::UnRegisterExtension(adaptiveMeshControlCmd());
    }

    static void RegisterTimePointContainer(const mdlExtension& amcs) {
        ddrModelExtension::RegisterExtension(timePointCmd(), amcs);
    }
    static void UnRegisterTimePointContainer() {
        ddrModelExtension::UnRegisterExtension(timePointCmd());
    }

    static void RegisterAdaptiveMeshConstraintContainer(const mdlExtension& amcs) {
        ddrModelExtension::RegisterExtension(adaptiveMeshConstraintCmd(), amcs);
    }
    static void UnRegisterAdaptiveMeshConstraintContainer() {
        ddrModelExtension::UnRegisterExtension(adaptiveMeshConstraintCmd());
    }

    static void RegisterIntegratedOutputSectionContainer(const mdlExtension& amcs) {
        ddrModelExtension::RegisterExtension(integratedOutputSectionCmd(), amcs);
    }
    static void UnRegisterIntegratedOutputSectionContainer() {
        ddrModelExtension::UnRegisterExtension(integratedOutputSectionCmd());
    }

    static void RegisterAmplitudeContainer(const mdlExtension& amplitudes) {
        ddrModelExtension::RegisterExtension(amplitudeCmd(), amplitudes);
    }
    static void UnRegisterAmplitudeContainer() {
        ddrModelExtension::UnRegisterExtension(amplitudeCmd());
    }

    static void RegisterFilterContainer(const mdlExtension& filters) {
        ddrModelExtension::RegisterExtension(filterCmd(), filters);
    }
    static void UnRegisterFilterContainer() {
        ddrModelExtension::UnRegisterExtension(filterCmd());
    }

    static void RegisterContactControlContainer(const mdlExtension& contactControls) {
        ddrModelExtension::RegisterExtension(contactControlCmd(), contactControls);
    }
    static void UnRegisterContactControlContainer() {
        ddrModelExtension::UnRegisterExtension(contactControlCmd());
    }

    static void RegisterContactInitContainer(const mdlExtension& initializations) {
        ddrModelExtension::RegisterExtension(contactInitializationCmd(), initializations);
    }
    static void UnRegisterContactInitContainer() {
        ddrModelExtension::UnRegisterExtension(contactInitializationCmd());
    }

    static void RegisterBCContainer(const mdlExtension& bcs) {
        ddrModelExtension::RegisterExtension(bcCmd(), bcs);
    }
    static void UnRegisterBCContainer() {
        ddrModelExtension::UnRegisterExtension(bcCmd());
    }

    static void RegisterLoadContainer(const mdlExtension& loads) {
        ddrModelExtension::RegisterExtension(loadCmd(), loads);
    }
    static void UnRegisterLoadContainer() {
        ddrModelExtension::UnRegisterExtension(loadCmd());
    }

    static void RegisterConstraintContainer(const mdlExtension& constraints) {
        ddrModelExtension::RegisterExtension(constraintCmd(), constraints);
    }
    static void UnRegisterConstraintContainer() {
        ddrModelExtension::UnRegisterExtension(constraintCmd());
    }

    static void RegisterConnectorContainer(const mdlExtension& connectors) {
        ddrModelExtension::RegisterExtension(connectorCmd(), connectors);
    }
    static void UnRegisterConnectorContainer() {
        ddrModelExtension::UnRegisterExtension(connectorCmd());
    }

    inline mdlRepository& GetMaterials();
    inline const mdlRepository& ConstGetMaterials() const;
    inline void SetMaterials(const mdlRepository&);
    inline int NumMaterials() const;

    inline mdlRepository& GetSections();
    inline const mdlRepository& ConstGetSections() const;
    inline void SetSections(const mdlRepository&);
    inline int NumSections() const;

    inline mdlRepository& GetBeamProfiles();
    inline const mdlRepository& ConstGetBeamProfiles() const;
    inline void SetBeamProfiles(const mdlRepository&);
    inline int NumBeamProfiles() const;

    inline mdlRepository& GetFields();
    inline const mdlRepository& ConstGetFields() const;
    inline void SetFields(const mdlRepository&);
    inline int NumFields() const;

    inline mdlRepository& GetFieldOutputs();
    inline const mdlRepository& ConstGetFieldOutputs() const;
    inline void SetFieldOutputs(const mdlRepository&);
    inline int NumFieldOutputs() const;

    inline mdlRepository& GetHistoryOutputs();
    inline const mdlRepository& ConstGetHistoryOutputs() const;
    inline void SetHistoryOutputs(const mdlRepository&);
    inline int NumHistoryOutputs() const;

    inline mdlRepository& GetInteractions();
    inline const mdlRepository& ConstGetInteractions() const;
    inline void SetInteractions(const mdlRepository&);
    inline int NumInteractions() const;

    inline mdlRepository& GetInteractionProperties();
    inline const mdlRepository& ConstGetInteractionProperties() const;
    inline void SetInteractionProperties(const mdlRepository&);
    inline int NumInteractionProperties() const;

    inline mdlRepository& GetSteps();
    inline const mdlRepository& ConstGetSteps() const;
    inline void SetSteps(const mdlRepository&);
    inline int NumSteps() const;

    inline mdlRepository& GetAdaptiveMeshControls();
    inline const mdlRepository& ConstGetAdaptiveMeshControls() const;
    inline void SetAdaptiveMeshControls(const mdlRepository&);
    inline int NumAdaptiveMeshControls() const;

    inline mdlRepository& GetTimePoints();
    inline const mdlRepository& ConstGetTimePoints() const;
    inline void SetTimePoints(const mdlRepository&);
    inline int NumTimePoints() const;

    inline mdlRepository& GetAdaptiveMeshConstraints();
    inline const mdlRepository& ConstGetAdaptiveMeshConstraints() const;
    inline void SetAdaptiveMeshConstraints(const mdlRepository&);
    inline int NumAdaptiveMeshConstraints() const;

    inline mdlRepository& GetIntegratedOutputSections();
    inline const mdlRepository& ConstGetIntegratedOutputSections() const;
    inline void SetIntegratedOutputSections(const mdlRepository&);
    inline int NumIntegratedOutputSections() const;

    inline mdlRepository& GetAmplitudes();
    inline const mdlRepository& ConstGetAmplitudes() const;
    inline void SetAmplitudes(const mdlRepository&);
    inline int NumAmplitudes() const;

    inline mdlRepository& GetFilters();
    inline const mdlRepository& ConstGetFilters() const;
    inline void SetFilters(const mdlRepository&);
    inline int NumFilters() const;

    inline mdlRepository& GetContactControls();
    inline const mdlRepository& ConstGetContactControls() const;
    inline void SetContactControls(const mdlRepository&);
    inline int NumContactControls() const;

    inline mdlRepository& GetContactInitializations();
    inline const mdlRepository& ConstGetContactInitializations() const;
    inline void SetContactInitializations(const mdlRepository&);
    inline int NumContactInitializations() const;

    inline mdlRepository& GetBCs();
    inline const mdlRepository& ConstGetBCs() const;
    inline void SetBCs(const mdlRepository&);
    inline int NumBCs() const;

    inline mdlRepository& GetLoads();
    inline const mdlRepository& ConstGetLoads() const;
    inline void SetLoads(const mdlRepository&);
    inline int NumLoads() const;

    inline mdlRepository& GetConstraints();
    inline const mdlRepository& ConstGetConstraints() const;
    inline void SetConstraints(const mdlRepository&);
    inline int NumConstraints() const;

    inline mdlRepository& GetConnectors();
    inline const mdlRepository& ConstGetConnectors() const;
    inline void SetConnectors(const mdlRepository&);
    inline int NumConnectors() const;

    ddrModelExtension::RegisterExtension;
    ddrModelExtension::Initialize;
    ddrModelExtension::Finalize;

protected:
    // Only allow ddrDdb to change the names.
    friend class ddrDdb;
    QString fileName; // 64, 8; 72, 9;
    QString modelName;  // 80, 10; 88, 11

private:
    clsUid m_ClsUid; // 96
};


inline mdlRepository& ddrModel::GetMaterials()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(materialCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetMaterials() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(materialCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetMaterials(const mdlRepository& materials)
{
    ddrModelExtension::SetExtension(materialCmd(), materials);
}

inline int ddrModel::NumMaterials() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(materialCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}

inline mdlRepository& ddrModel::GetSections()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(sectionCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetSections() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(sectionCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetSections(const mdlRepository& sections)
{
    ddrModelExtension::SetExtension(sectionCmd(), sections);
}

inline int ddrModel::NumSections() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(sectionCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}

inline mdlRepository& ddrModel::GetBeamProfiles()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(profileCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetBeamProfiles() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(profileCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetBeamProfiles(const mdlRepository& beamprofiles)
{
    ddrModelExtension::SetExtension(profileCmd(), beamprofiles);
}

inline int ddrModel::NumBeamProfiles() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(profileCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}

inline mdlRepository& ddrModel::GetFields()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(fieldCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetFields() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(fieldCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetFields(const mdlRepository& fields)
{
    ddrModelExtension::SetExtension(fieldCmd(), fields);
}

inline int ddrModel::NumFields() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(fieldCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}

inline mdlRepository& ddrModel::GetFieldOutputs()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(fieldOutputRequestCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetFieldOutputs() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(fieldOutputRequestCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetFieldOutputs(const mdlRepository& fieldOutputs)
{
    ddrModelExtension::SetExtension(fieldOutputRequestCmd(), fieldOutputs);
}

inline int ddrModel::NumFieldOutputs() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(fieldOutputRequestCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}

inline mdlRepository& ddrModel::GetHistoryOutputs()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(historyOutputRequestCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetHistoryOutputs() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(historyOutputRequestCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetHistoryOutputs(const mdlRepository& historyOutputs)
{
    ddrModelExtension::SetExtension(historyOutputRequestCmd(), historyOutputs);
}

inline int ddrModel::NumHistoryOutputs() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(historyOutputRequestCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}

inline mdlRepository& ddrModel::GetInteractions()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(interactionCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetInteractions() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(interactionCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetInteractions(const mdlRepository& interactions)
{
    ddrModelExtension::SetExtension(interactionCmd(), interactions);
}

inline int ddrModel::NumInteractions() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(interactionCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}

inline mdlRepository& ddrModel::GetInteractionProperties()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(interactionPropertyCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetInteractionProperties() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(interactionPropertyCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetInteractionProperties(const mdlRepository& interactionProperties)
{
    ddrModelExtension::SetExtension(interactionPropertyCmd(), interactionProperties);
}

inline int ddrModel::NumInteractionProperties() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(interactionPropertyCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}

inline mdlRepository& ddrModel::GetSteps()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(stepCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetSteps() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(stepCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetSteps(const mdlRepository& steps)
{
    ddrModelExtension::SetExtension(stepCmd(), steps);
}

inline int ddrModel::NumSteps() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(stepCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size() - 1;
}

inline mdlRepository& ddrModel::GetAdaptiveMeshControls()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(adaptiveMeshControlCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetAdaptiveMeshControls() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(adaptiveMeshControlCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetAdaptiveMeshControls(const mdlRepository& adaptiveMeshControls)
{
    ddrModelExtension::SetExtension(adaptiveMeshControlCmd(), adaptiveMeshControls);
}

inline int ddrModel::NumAdaptiveMeshControls() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(adaptiveMeshControlCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}

inline mdlRepository& ddrModel::GetTimePoints()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(adaptiveMeshControlCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetTimePoints() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(adaptiveMeshControlCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetTimePoints(const mdlRepository& adaptiveMeshControls)
{
    ddrModelExtension::SetExtension(adaptiveMeshControlCmd(), adaptiveMeshControls);
}

inline int ddrModel::NumTimePoints() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(adaptiveMeshControlCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}

inline mdlRepository& ddrModel::GetAdaptiveMeshConstraints()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(adaptiveMeshControlCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetAdaptiveMeshConstraints() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(adaptiveMeshControlCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetAdaptiveMeshConstraints(const mdlRepository& adaptiveMeshControls)
{
    ddrModelExtension::SetExtension(adaptiveMeshControlCmd(), adaptiveMeshControls);
}

inline int ddrModel::NumAdaptiveMeshConstraints() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(adaptiveMeshControlCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}


inline mdlRepository& ddrModel::GetIntegratedOutputSections()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(integratedOutputSectionCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetIntegratedOutputSections() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(integratedOutputSectionCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetIntegratedOutputSections(const mdlRepository& integratedOutputSections)
{
    ddrModelExtension::SetExtension(integratedOutputSectionCmd(), integratedOutputSections);
}

inline int ddrModel::NumIntegratedOutputSections() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(integratedOutputSectionCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}

inline mdlRepository& ddrModel::GetAmplitudes()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(amplitudeCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetAmplitudes() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(amplitudeCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetAmplitudes(const mdlRepository& amplitudes)
{
    ddrModelExtension::SetExtension(amplitudeCmd(), amplitudes);
}

inline int ddrModel::NumAmplitudes() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(amplitudeCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}

inline mdlRepository& ddrModel::GetFilters()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(filterCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetFilters() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(filterCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetFilters(const mdlRepository& filters)
{
    ddrModelExtension::SetExtension(filterCmd(), filters);
}

inline int ddrModel::NumFilters() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(filterCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}

inline mdlRepository& ddrModel::GetContactControls()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(contactControlCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetContactControls() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(contactControlCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetContactControls(const mdlRepository& contactControls)
{
    ddrModelExtension::SetExtension(contactControlCmd(), contactControls);
}

inline int ddrModel::NumContactControls() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(contactControlCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}


inline mdlRepository& ddrModel::GetContactInitializations()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(contactInitializationCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetContactInitializations() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(contactInitializationCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetContactInitializations(const mdlRepository& contactInitializations)
{
    ddrModelExtension::SetExtension(contactInitializationCmd(), contactInitializations);
}

inline int ddrModel::NumContactInitializations() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(contactInitializationCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}


inline mdlRepository& ddrModel::GetBCs()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(bcCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetBCs() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(bcCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetBCs(const mdlRepository& bcs)
{
    ddrModelExtension::SetExtension(bcCmd(), bcs);
}

inline int ddrModel::NumBCs() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(bcCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}

inline mdlRepository& ddrModel::GetLoads()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(loadCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetLoads() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(loadCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetLoads(const mdlRepository& loads)
{
    ddrModelExtension::SetExtension(loadCmd(), loads);
}

inline int ddrModel::NumLoads() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(loadCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}

inline mdlRepository& ddrModel::GetConstraints()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(constraintCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetConstraints() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(constraintCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetConstraints(const mdlRepository& constraints)
{
    ddrModelExtension::SetExtension(constraintCmd(), constraints);
}

inline int ddrModel::NumConstraints() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(constraintCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}

inline mdlRepository& ddrModel::GetConnectors()
{
    mdlExtension& retval = ddrModelExtension::GetExtension(connectorCmd()).GetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline const mdlRepository& ddrModel::ConstGetConnectors() const
{
    const mdlExtension& retval = ddrModelExtension::ConstGetExtension(connectorCmd()).ConstGetValue();
    return dynamicCastRef(mdlRepository, retval);
}

inline void ddrModel::SetConnectors(const mdlRepository& connectors)
{
    ddrModelExtension::SetExtension(connectorCmd(), connectors);
}

inline int ddrModel::NumConnectors() const
{
    const mdlExtension& cont = ddrModelExtension::ConstGetExtension(connectorCmd()).ConstGetValue();
    const mdlRepository& rep = dynamicCastRef(mdlRepository, cont);
    return rep.Size();
}

COWARRAYCOW2_DECL(ddrModel, cowVirtual);

#endif