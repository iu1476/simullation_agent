#ifndef odbDiscreteEntity_h
#define odbDiscreteEntity_h

// Begin local includes
#include <odbEnum.h>
#include <odbSequenceElementClass.h>
#include <odbSetRepository.h>
#include <odbElemCtrlParams.h>
// End local includes


class odbDiscreteEntity
{
public:
    // member access
    QString name() const;
    odbEnum::odbDimensionEnum embeddedSpace() const;
    odbEnum::odbPartTypeEnum type() const;

    // node and elements 
    odbElement elements(int i) const;
    odbSequenceElement& elements() const;
    odbElement getElementFromLabel(int label) const;
    odbNode nodes(int i) const;
    odbSequenceNode& nodes() const;
    odbNode getNodeFromLabel(int label) const;
    const odbSequenceElementClass& elementClasses() const;


    // node, element, and surface sets
    // retrieve set containers (create: see Instance, Part, Assembly)
    odbSetRepository& nodeSets(bool internal = false) const;
    odbSetRepository& elementSets(bool internal = false) const;
    odbSetRepository& surfaces(bool internal = false) const;

    // Interface for adding nodes and elements to the component
    virtual void addNodes(
        const odbSequenceInt& labels,
        const odbSequenceSequenceFloat& coordinates,
        const QString& setName = QString()) = 0;
    virtual void addElements(
        const odbSequenceInt& labels,
        const odbSequenceSequenceInt& connectivity,
        const QString& elementType,
        const QString& setName = QString(),
        const odbSectionCategory& sectionCategory = odbSectionCategory(),
        const odbElemCtrlParams& elemCtrls = odbElemCtrlParams()) = 0;

    static odbSequenceInt nodesLabelsFromNodeTypeFace(
        const odbSequenceInt& elementNodeLabels,
        const QString& elementType,
        odbEnum::odbElementFaceEnum);


protected:

    QString m_name; // 8, 1; 16, 2
    odbEnum::odbDimensionEnum m_embeddedSpace; // 24, 6
    odbEnum::odbPartTypeEnum m_type; // 28, 7
    odbMeshCOW m_mesh; // 32
    odbSequenceElement m_elCon; // 48
    odbSequenceNode m_nCon; // 104

public:   // undocumented and unsupported
    odbDiscreteEntity();
    odbDiscreteEntity(
        const QString& name,
        odbEnum::odbDimensionEnum space,
        odbEnum::odbPartTypeEnum type,
        const odbMesh& mesh,
        bool readInternalSets = false
    );

private:

    mutable odbSequenceElementClass m_classCon; // 160
    mutable odbSetRepository m_nodeSetCon; // 192
    mutable odbSetRepository m_elementSetCon; // 384
    mutable odbSetRepository m_surfaceSetCon; // 576
    bool m_readInternalSets; // 768

};

#endif // odbDiscreteEntity_h