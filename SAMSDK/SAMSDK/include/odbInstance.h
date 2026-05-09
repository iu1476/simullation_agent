#ifndef odbInstance_h
#define odbInstance_h

// Begin local includes
#include <odbEnum.h>
#include <odbNode.h>
#include <odbSequenceNode.h>
#include <odbElement.h>
#include <odbSequenceElement.h>
#include <odbSet.h>
#include <odbSetRepository.h>
#include <odbDiscreteEntity.h>

#include <cowCOW.h>
#include <cowList.h>
// End local includes

// Forward Declarations
class ddbPartInstance;
COWCOW_DECL(ddbPartInstance);
class odbDatumCsys;
class odbSet;
class odbSection;
class odbSectionAssignment;
class odbSequenceSectionAssignment;
class odbMaterialOrientation;
class odbSequenceMaterialOrientation;
class odbRebarOrientation;
class odbSequenceRebarOrientation;
class odbConnectorOrientation;
class odbSequenceConnectorOrientation;
class odbBeamOrientation;
class odbSequenceBeamOrientation;
class odbAnalyticSurface;
struct odiKSubsetStruct;
COWLIST_DECL(odiKSubsetStruct, odiKSubsetStructList);
typedef odiKSubsetStructList ddbSubsetStructList;
class odbRigidBody;
class odbSequenceRigidBody;
class odbSequenceAnalyticSurfaceSegment;

class odbInstance : public odbDiscreteEntity
{
public:
    // set 
    odbSet& NodeSet(const QString& name,
        const odbSequenceNode& nodes);
    odbSet& NodeSet(const QString& name,
        const odbSequenceInt& nodeLabels,
        bool internal = false, bool unsorted = false);

    odbSet& ElementSet(const QString& name,
        const odbSequenceElement& els);
    odbSet& ElementSet(const QString& name,
        const odbSequenceInt& elementLabels,
        bool internal = false);

    odbSet& Surface(const QString& name,
        const odbSequenceElement& els,
        const odbSequenceElementFace& faces);
    odbSet& Surface(const QString& name,
        const odbSequenceInt& elementLabels,
        const odbSequenceElementFace& faces,
        bool internal = false);
    void assignSection(const odbSet& elset, const odbSection& section, float offset = 0);
    odbSectionAssignment sectionAssignment(int index) const;
    odbSequenceSectionAssignment sectionAssignments() const;

    odbDatumCsys  DatumCsysByThreePoints(const QString& name,
        const odbEnum::odbDatumCsysTypeEnum,
        const odbSequenceFloat& origin,
        const odbSequenceFloat& point1,
        const odbSequenceFloat& point2);

    void assignMaterialOrientation(const odbSet& elset,
        const odbDatumCsys& localCsys,
        odbEnum::odbAxisEnum axis = odbEnum::AXIS_1,
        float angle = 0,
        odbEnum::odbStackDirectionEnum stack = odbEnum::STACK_3);
    odbMaterialOrientation materialOrientation(int index) const;
    odbSequenceMaterialOrientation materialOrientations() const;

    void assignRebarOrientation(const odbSet& elset,
        const odbDatumCsys& localCsys,
        odbEnum::odbAxisEnum axis = odbEnum::AXIS_1,
        float angle = 0);
    odbRebarOrientation rebarOrientation(int index) const;
    odbSequenceRebarOrientation rebarOrientations() const;

    void assignBeamOrientation(const odbSet& elset,
        odbEnum::odbOrientationMethodEnum method,
        const odbSequenceFloat& vector);
    odbBeamOrientation beamOrientation(int index) const;
    odbSequenceBeamOrientation beamOrientations() const;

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

    // solverInput snippet
    void setSolverInput(const QString& solverInput);
    QString solverInput() const;
    // analytic rigid surfaces
    odbAnalyticSurface AnalyticRigidSurface(QString surfaceName,
        QString type,
        double filletRadius,
        const odbSequenceAnalyticSurfaceSegment& segments,
        const odbSequenceSequenceFloat& localCoordData = odbSequenceSequenceFloat());
    odbAnalyticSurface AnalyticRigidSurf2DPlanar(QString surfaceName,
        double filletRadius,
        const odbSequenceAnalyticSurfaceSegment& segments);
    odbAnalyticSurface AnalyticRigidSurfExtrude(QString surfaceName,
        double filletRadius,
        const odbSequenceAnalyticSurfaceSegment& segments,
        const odbSequenceSequenceFloat& localCoordData = odbSequenceSequenceFloat());
    odbAnalyticSurface AnalyticRigidSurfRevolve(QString surfaceName,
        double filletRadius,
        const odbSequenceAnalyticSurfaceSegment& segments,
        const odbSequenceSequenceFloat& localCoordData = odbSequenceSequenceFloat());
    bool hasAnalyticSurface() const;
    odbAnalyticSurface analyticSurface() const;
    odbRigidBody RigidBody(const odbSet& refNodeSet,
        bool isothermal = false,
        QString position = "INPUT");
    odbSequenceRigidBody rigidBodies() const;

protected:
    ddbPartInstanceCOW m_instance;

public:   // undocumented and unsupported
    odbInstance();
    odbInstance(const QString& name,
        odbEnum::odbDimensionEnum space,
        const ddbPartInstance& i,
        const odbMesh& mesh);
    odbInstance(const QString& name,
        odbEnum::odbDimensionEnum space,
        odbEnum::odbPartTypeEnum type,
        const ddbPartInstance& i,
        const odbMesh& mesh,
        bool readInternalSets = false);

    ddbPartInstance instance() const;
    const odbMesh& mesh() const;

    bool IsSetNameTaken(const QString& name);

    void summaryValue1(QString&) const {};
    void summaryValue2(QString&) const {};
};

COWCOW_DECL(odbInstance);

#endif // odbInstance_h