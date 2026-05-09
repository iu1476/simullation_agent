/*   -*- mode: c++ -*-   */
#ifndef inpFakePartVisitor_h
#define inpFakePartVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpFakePartVisitor
//
// Description: Setup fake part, instance and assembly keywords.
//

// Includes

// Forward declarations

// Begin local includes

#include <inpVisitor.h>
#include <inpKeyword.h>
#include <inpCoord.h>
#include <inpElement.h>
#include <inpMSetMap.h>
#include <inpMSurfaceMap.h>
#include <cowListInt.h>
#include <cowListString.h>
#include <cowMapString2String.h>
#include <inpMInstancePartNameMap.h>
#include <inpTransformationMap.h>

// Class definition

class inpFakePartVisitor : public inpVisitor
{
public:

    inpFakePartVisitor(const inpCoordMap&,
        const inpMSetMap& nsets,
        const inpElementMap&,
        const inpMSetMap& elsets,
        const bool isSymModeGen = false);
    virtual ~inpFakePartVisitor();

    virtual void VisitList(inpKeywordList&);
    virtual void Visit(inpKeyword&);

    virtual inpKeywordList Keywords();
    const inpCoordMap& ConstGetCoordMap() const { return newCoordMap; }
    const inpElementMap& ConstGetElementMap() const { return newElementMap; }
    const inpMSurfaceMap& ConstGetPartSurfaces() const { return partSurfaces; }
    const inpMInstancePartNameMap& ConstGetInstancePartNames() const {
        return instancePartNames;
    }

protected:
    // helper functions to avoid code repetition for inheritance
    void CreatePartKeywordsForDeformablePart();
    void KeywordsEnding(inpKeywordList&);
    void GatherSurfacePartNames(const inpKeyword& keyword, bool& nameLess,
        QString& partName, QString& surfaceName);
    void CreatePartEntry(const QString& partName);
    void AddAnalyticalSurfaceNameToPartMap(bool nameLess,
        const QString& partName,
        const QString& surfaceName);
    void CreateRigidBodyPartEntry(const QString& partName);

    virtual void DefaultAction(inpKeyword&); // Should not be called

    virtual void VisitBlockage(inpKeyword&);
    virtual void VisitBoundary(inpKeyword&);
    virtual void VisitBucklingReductionFactors(inpKeyword&);
    virtual void VisitConnectorContactForce(inpKeyword&);
    virtual void VisitConnectorSection(inpKeyword&);
    virtual void VisitContactDamping(inpKeyword&);
    virtual void VisitCoupling(inpKeyword&);
    virtual void VisitDamping(inpKeyword&);
    virtual void VisitDsload(inpKeyword&);
    virtual void VisitDashpot(inpKeyword&);
    virtual void VisitDesignVariation(inpKeyword&);
    virtual void VisitElset(inpKeyword&);
    virtual void VisitElFile(inpKeyword&);
    virtual void VisitElPrint(inpKeyword&);
    virtual void VisitEndStep(inpKeyword&);
    virtual void VisitEulerianSection(inpKeyword&);
    virtual void VisitFastener(inpKeyword&);
    virtual void VisitFriction(inpKeyword&);
    virtual void VisitGapConductance(inpKeyword&);
    virtual void VisitGapHeatGeneration(inpKeyword&);
    virtual void VisitGapRadiation(inpKeyword&);
    virtual void VisitHeatCap(inpKeyword&);
    virtual void VisitInitialConditions(inpKeyword& keyword);
    virtual void VisitInertiaRelief(inpKeyword& keyword);
    virtual void VisitIts(inpKeyword&);
    virtual void VisitJointedMaterial(inpKeyword&);
    virtual void VisitJoint(inpKeyword&);
    virtual void VisitKinematicCoupling(inpKeyword&);
    virtual void VisitMass(inpKeyword&);
    virtual void VisitNset(inpKeyword&);
    virtual void VisitIntegratedOutputSection(inpKeyword&);
    virtual void VisitPrestressHold(inpKeyword&);
    virtual void VisitRigidBody(inpKeyword&);
    virtual void VisitRigidSurface(inpKeyword&);
    virtual void VisitRotaryInertia(inpKeyword&);
    virtual void VisitSectionPoints(inpKeyword&);
    virtual void VisitSpring(inpKeyword&);
    virtual void VisitStep(inpKeyword&);
    virtual void VisitSurface(inpKeyword&);
    virtual void VisitSurfaceBehavior(inpKeyword&);
    virtual void VisitSurfaceDefinition(inpKeyword&);

    // Helper functions

    virtual bool AddElementsAndTheirNodes(const QString& partName,
        const cowListInt& elementIds);
    bool AddElementsAndTheirNodes(const QString& partName,
        const QString& elsetName);
    bool AddRefNode(
        const gslMatrix& preTransform,
        const QString& partName,
        const QString& nsetName,
        bool orphanRefNode = false);
    bool AddRefNode(
        const gslMatrix& preTransform,
        const QString& partName,
        const int id,
        bool orphanRefNode = false);
    cowListString PartsSpannedByRefNode(
        const int id) const;
    cowListString PartsSpannedById(
        const cowMapString2ListInt& map,
        const int id) const;
    cowListString PartsSpannedByNodeIds(
        const int* ids, int nids) const;
    virtual void AppendNodeKeywords(
        const cowMapString2ListInt& refNodeMap);
    cowMapString2ListInt RemoveRedundantRefNodes(
        const cowMapString2ListInt& refNodeMap);
    inpKeywordEnm FindLastParentKey(
        const inpKeywordList&,
        const cowListInt&,
        const inpKeywordEnm&) const;
    bool IsSuboptionRange(const inpKeywordList& keywordList,
        const int startPosition,
        const int position) const;
    cowMapString2ListInt RemoveDuplicateRefNodes(
        const cowMapString2ListInt& refNodeMap);
    bool IsReferenceNode(
        const int* elementNodes, int nids) const;
    void MoveReferenceNodes(
        const int id, const QString& partName);
    virtual void AssignElementsAndKeywords(
        const cowListInt& ids,
        const cowListInt& unassignedIds);
    virtual void InsertAssemblyElementKeywords();
    void AppendToParent(
        const cowListInt& parentKeys,
        const inpKeyword& keyword);
    cowListString ElementTypeList(
        const inpMapInt2Element& eMap) const;
    virtual void AppendElementKeywords(inpKeywordList& keywords) const;
    void ProcessRebarKeywords(inpKeyword& keyword);
    gslMatrix ComputeCoordSystemFromPointsABC(const gslPoint&,
        const gslPoint&, const gslPoint&);
    gslMatrix ComputeCoordSystemFromPointsAB(const gslPoint&,
        const gslPoint&);
    gslMatrix ProcessRigidSurfaceLocalSystem(inpKeyword&);
    void AppendInstancePositioningData(inpKeyword&, const gslMatrix&);

    cowListString GetEulerianPartNames() const;
    cowListString GetEulerianElsetNamesForPart(const QString& thatPartName) const;

    // Members

    cowListInt modelSuboptions; // 176
    cowListInt assemblySuboptions; // 208
    cowListInt partSuboptions; // 240
    cowListInt processedKeys; // 272

    inpKeywordList modelKeywords; // 304
    inpKeywordList assemblyKeywords; // 336
    inpKeywordList partKeywords; // 368
    inpKeywordList unassignedKeywords; // 400

    inpKeywordListMap partKeywordMap; // 464
    inpKeywordListMap stepKeywordMap; // 488
    cowListString stepsOrder; // 512
    cowListString m_ridigElementParts; // 544

    // Node, Element, Nset and Elset maps

    inpCoordMap coordMap; // 576
    inpCoordMap newCoordMap; // 768

    inpElementMap elementMap; // 960
    inpElementMap newElementMap; // 992

    inpMSetMap elsets; // 1024
    inpMSetMap nsets; // 1072

    cowMapString2ListInt refNodeMap; // 1120

    cowListInt orphanRefNodes; // 1144
    // Element and node based surfaces are assembly level entities
    // visible to inpAssemblySurfaceVisitor.  Analytical surfaces
    // form they own parts and must be stored for later recovery.
    inpMSurfaceMap partSurfaces; // 1176
    inpMInstancePartNameMap instancePartNames; // 1224
    bool isSymModelGen;// 1256
    inpTransformationMap fakePartTransformations; // 1264
    bool hasModelSpringParentKeywords; // 1296

    cowMapString2String m_eulerianSetsToParts; // 1304


};

#endif /* inpVisitor_h */