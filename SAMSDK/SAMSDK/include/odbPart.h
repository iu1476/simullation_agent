#ifndef odbPart_h
#define odbPart_h

// Begin local includes
#include <odbEnum.h>
#include <odbDiscreteEntity.h>
#include <odbSectionCategory.h>
#include <odbElemCtrlParams.h>
// End local includes

// Forward Declarations

class ddbPart;
COWCOW_DECL(ddbPart);
class odbDatumCsys;
class odbSet;
class odbSection;
class odbSectionAssignment;
class odbSequenceSectionAssignment;
class odbConnectorOrientation;
class odbSequenceConnectorOrientation;
class odbMaterialOrientation;
class odbSequenceMaterialOrientation;
class odbRebarOrientation;
class odbSequenceRebarOrientation;
class odbBeamOrientation;
class odbSequenceBeamOrientation;

struct odiKSubsetStruct;
COWLIST_DECL(odiKSubsetStruct, odiKSubsetStructList);
typedef odiKSubsetStructList ddbSubsetStructList;
class odbAnalyticSurface;
class odbRigidBody;
class odbSequenceRigidBody;
class odbSequenceAnalyticSurfaceSegment;

class odbPart : public odbDiscreteEntity
{
public:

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
    bool hasDatumCsys(const QString& name) const;
    odbDatumCsys datumCsys(const QString& name) const;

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

    // solverInput snippet
    void setSolverInput(const QString& solverInput);
    QString solverInput() const;
    // rigid bodies and analytic_surface
    // analytic rigid surfaces
    odbAnalyticSurface AnalyticRigidSurface(QString surfaceName,
        QString type,
        double filletRadius,
        const odbSequenceAnalyticSurfaceSegment& segments);
    odbAnalyticSurface AnalyticRigidSurf2DPlanar(QString surfaceName,
        double filletRadius,
        const odbSequenceAnalyticSurfaceSegment& segments);
    odbAnalyticSurface AnalyticRigidSurfExtrude(QString surfaceName,
        double filletRadius,
        const odbSequenceAnalyticSurfaceSegment& segments);
    odbAnalyticSurface AnalyticRigidSurfRevolve(QString surfaceName,
        double filletRadius,
        const odbSequenceAnalyticSurfaceSegment& segments);
    bool hasAnalyticSurface() const;
    odbAnalyticSurface analyticSurface() const;
    odbRigidBody RigidBody(const odbSet& refNodeSet,
        bool isothermal = false,
        QString position = "INPUT");
    odbSequenceRigidBody rigidBodies() const;

private:
    ddbPartCOW m_part; // 776, 97

public:   // undocumented and unsupported
    odbPart();
    odbPart(const QString& name,
        odbEnum::odbDimensionEnum space,
        const ddbPart& p,
        const odbMesh& m);
    ddbPart part() const;
    const odbMesh& mesh() const;
    void summaryValue1(QString&) const {};
    void summaryValue2(QString&) const {};
};

typedef odbPart odbDiscretePart; // for backward compatibility

#endif // odbPart_h