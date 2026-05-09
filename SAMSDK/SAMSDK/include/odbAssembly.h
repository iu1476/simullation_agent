#ifndef odbAssembly_h
#define odbAssembly_h

// Begin local includes
#include <odbDiscreteEntity.h>

// Forward declarations
class odbSection;
class odbSectionAssignment;
class odbSequenceSectionAssignment;
class odbConnectorOrientation;
class odbSequenceConnectorOrientation;
class ddbAssembly;
COWARRAYCOW_DECL(ddbAssembly);
class ddbModel;
COWCOW_DECL(ddbModel);
class odbSet;
class odbPart;
class odbInstance;
class odbInstanceRepository;
COWCOW_DECL(odbInstanceRepository);
class odbDatumCsysRepository;
COWCOW_DECL(odbDatumCsysRepository);
class odbDatumCsys;
class odbSequenceSequenceFloat;
class odbRigidBody;
class odbSequenceRigidBody;
class odbSequencePretensionSection;

class odbAssembly : public odbDiscreteEntity
{
public:
    // sets, see also odbDiscreteEntity
    odbSet& NodeSet(const QString& name,
        const odbSequenceString& instanceNames,
        const odbSequenceSequenceInt& nodeLabels,
        bool internal = false, bool unsorted = false);
    odbSet& ElementSet(const QString& name,
        const odbSequenceString& instanceNames,
        const odbSequenceSequenceInt& elementLabels,
        bool internal = false);
    odbSet& Surface(const QString& name,
        const odbSequenceString& instanceNames,
        const odbSequenceSequenceInt& elementLabels,
        const odbSequenceSequenceElementFace& faces,
        bool internal = false);

    // instance
    odbInstance& Instance(const QString& name,
        const odbPart& part,
        const odbSequenceSequenceFloat& transForm =
        odbSequenceSequenceFloat());
    odbInstanceRepository& instances();
    const odbInstanceRepository& instances() const;
    odbDatumCsys& DatumCsysByThreePoints(const QString&,
        const odbEnum::odbDatumCsysTypeEnum,
        const odbSequenceFloat& origin,
        const odbSequenceFloat& point1,
        const odbSequenceFloat& point2);
    odbDatumCsys& DatumCsysByThreeNodes(const QString&,
        const odbEnum::odbDatumCsysTypeEnum,
        const odbNode& origin,
        const odbNode& point1,
        const odbNode& point2);
    odbDatumCsys& DatumCsysBy6dofNode(const QString&,
        const odbEnum::odbDatumCsysTypeEnum,
        const odbNode& origin);
    odbDatumCsys& DatumCsysByThreeCircNodes(const QString&,
        const odbEnum::odbDatumCsysTypeEnum,
        const odbNode&,
        const odbNode&,
        const odbNode&);
    odbDatumCsys& DatumCsys(const QString&, const odbDatumCsys&);
    void DeleteDatumCsys(const QString&);
    odbDatumCsysRepository& datumCsyses();

    void SectionAssignment(const odbSet& elset, const odbSection& section, double offset = 0);
    odbSectionAssignment sectionAssignments(int index) const;
    odbSequenceSectionAssignment sectionAssignments() const;

    void ConnectorOrientation(const odbSet& elset,
        const odbDatumCsys& csys,
        odbEnum::odbAxisEnum axis,
        double angle,
        bool orient2sameAs1 = false);
    void ConnectorOrientation(const odbSet& elset,
        const odbDatumCsys& csys1,
        odbEnum::odbAxisEnum axis1,
        double angle1,
        const odbDatumCsys& csys2,
        odbEnum::odbAxisEnum axis2,
        double angle2);
    odbConnectorOrientation connectorOrientation(int index) const;
    odbSequenceConnectorOrientation connectorOrientations() const;
    odbRigidBody RigidBody(const odbSet& refNodeSet,
        bool isothermal = false,
        QString position = "INPUT");
    odbSequenceRigidBody rigidBodies() const;
    odbSequencePretensionSection pretensionSections() const;

    // Interface for adding nodes and elements to the component
    virtual void addNodes(
        const odbSequenceInt& labels,
        const odbSequenceSequenceFloat& coordinates,
        const QString& setName = QString());
    virtual void addElements(
        const odbSequenceInt& labels,
        const odbSequenceSequenceInt& connectivity,
        const QString& elementType,
        const QString& setName = QString(),
        const odbSectionCategory& sectionCategory = odbSectionCategory(),
        const odbElemCtrlParams& elemCtrls = odbElemCtrlParams());
    void addElements(
        const odbSequenceInt& labels,
        const odbSequenceSequenceInt& connectivity,
        const odbSequenceString& instanceNames,
        const QString& elementType,
        const QString& setName = QString(),
        const odbSectionCategory& sectionCategory = odbSectionCategory(),
        const odbElemCtrlParams& elemCtrls = odbElemCtrlParams());
    // solverInput snippet
    void setSolverInput(const QString& solverInput);
    QString solverInput() const;

    void setName(const QString& name);

private:
    ddbAssemblyCOW m_assembly; // 776, 97
    ddbModelCOW m_model; // 792, 99

    odbInstanceRepositoryCOW m_instanceCon; // 808
    /*todo
    odbDatumCsysRepositoryCOW m_datumCsysCon; //824
    */
    
    // utility methods for error checking
    void checkElementLabelsAndConnectivityData(const QString& elementType,
        const odbSequenceInt& labels,
        const odbSequenceSequenceInt& connectivity);
    void checkElementType(const QString& elementType);
    void updateConnectivityDataForGroundedConnectors(const QString& elementType,
        odbSequenceSequenceInt& conn);

public:   // undocumented and unsupported
    odbAssembly();
    odbAssembly(const QString& name,
        const ddbAssembly& assy,
        const ddbModel& model);

    const ddbAssembly& Assembly() const;
    const ddbModel& Model() const;
    const odbMeshList& meshList() const;
    void Read(bool readInternalSets = false);
    void ReadAssembly();
    void ReadInstances(bool readInternalSets = false);
    void ReadDatumCsyses();
    void ReadSets(bool readInternalSets = false);

    odbSet& ModifyNodeSet(const QString& name,
        const odbSequenceString& instanceNames,
        const odbSequenceSequenceInt& nodeLabels,
        bool internal = false,
        bool unsorted = false);
    odbSet& ModifyElementSet(const QString& name,
        const odbSequenceString& instanceNames,
        const odbSequenceSequenceInt& elementLabels,
        bool internal = false);
    odbSet& ModifySurface(const QString& name,
        const odbSequenceString& instanceNames,
        const odbSequenceSequenceInt& elementLabels,
        const odbSequenceSequenceElementFace& faces,
        bool internal = false);
};

COWCOW_DECL(odbAssembly);

#endif // odbAssembly_h