// Begin local includes
#include <cowBtreeStringListString.h>
#include <cowMapString2ListInt.h>
#include <ftrPrimaryObject.h>
#include <ftrPrimaryObjShortcut.h>
#include <g3dPoint.h>
#include <g3dVector.h>
#include <gdyCompositeHitSetMap.h>
#include <kseCSectionContainer.h>
#include <omiIntTablePtr.h>
#include <qreKSymConst.h>

class asoFPartInstance;
class asoKAssembly;
class ftrPrimaryObject;
class gdyCompositeHitSet;
class kseCSection;
class omuArguments;
class ptoCCompositeLayup;
class ptoCMaterialOrientation;
class ptoCPartAttributeList;
class ptoKPart;

void kseKSectionAssignmentsFromLayup(const ptoCCompositeLayup& layup,
    const QString& partName, const QString& piName, const ftrPrimaryObject& po,
    const QString& modelName, const QString& layupName,
    gdyCompositeHitSetMap& compositeHitSetMap, kseCSectionContainer& sectCont,
    ptoCPartAttributeList& layupAssignments, ptoCPartAttributeList& layupOrientations);

bool kseKGetSectionAndOffsetFromArgs(omuArguments& args, float& offset,
    kseCSectionContainer& newSections, QString& sectionName,
    QString& title);

void kseKGetShellThickness(const kseCSection& s,
    double offsetFraction,
    double& posThickness,
    double& negThickness,
    double& maxThickness);

void kseKInsertShellThickness(int key,
    double posThickness,
    double negThickness,
    omiIntTablePtr*& shellThick,
    asoKContactSearchDomainEnm domain);

bool kseKThicknessTableBuilder(const QString& instName,
    int partOrInstanceId,
    const ptoKPart* part,
    const ftrPrimaryObjShortcut& po,
    asoKContactSearchDomainEnm domain,
    double& maxThickness,
    omiIntTablePtr*& shellThick);

bool kseKGetThicknessTableFromInstance(const asoFPartInstance* inst,
    const ftrPrimaryObjShortcut& po,
    asoKContactSearchDomainEnm domain,
    double& maxThickness,
    omiIntTablePtr*& shellThick);

bool kseKGetThicknessTableFromPart(const ptoKPart* part,
    const ftrPrimaryObjShortcut& po,
    asoKContactSearchDomainEnm domain,
    double& maxThickness,
    omiIntTablePtr*& shellThick);

bool kseKConnectorSectionAssignmentsExistOnRegion(
    gdyCompositeHitSet hits,
    const asoKAssembly* assy,
    const QString& modelName
);

bool kseKEvaluateDiscreteOrientation(
    const ptoCMaterialOrientation& mo,
    const ftrPrimaryObject& po, 
    const gdyCompositeHitSet* normalHits,
    const gdyCompositeHitSet* primaryHits, 
    const QString& modelName,
    const g3dListPoint& atPts, 
    bool projectOnShells,
    g3dListVector& dir1, 
    g3dListVector& dir2, 
    g3dListVector& dir3, 
    g3dListVector& refDirs,
    const double plyRotation, 
    bool addRotation = false
);


void kseKBeamCosinesTableBuilder(
    const QString& instName,
    int partOrInstanceId,
    const ptoKPart* part,
    const ftrPrimaryObject* po,
    const QString& modelName,
    bool isGeometryDomain,
    double*& dirCosinesList,
    int*& entityMapList,
    int*& meshMapList
);

void kseKGetBeamCosinesTableFromInstance(
    const asoFPartInstance* inst,
    const ftrPrimaryObject* po,
    const QString& modelName,
    bool isGeometryDomain,
    double*& dirCosinesList,
    int*& entityMapList,
    int*& meshMapList
);

void kseKGetBeamCosinesTableFromPart(
    const ptoKPart* part,
    const ftrPrimaryObject* po,
    const QString& modelName,
    bool isGeometryDomain,
    double*& dirCosinesList,
    int*& entityMapList,
    int*& meshMapList
);

void kseKGetSectionAssignmentInformationForPart(
    const ptoKPart* currentPart,
    const QString& modelName,
    const gdyCompositeHitSet* hitset,
    cowMapString2ListInt& sectionNameToHitsMap,
    gdyCompositeHitSet& leftoverHits
);

void kseKFindSectionAssignments(
    gdyCompositeHitSet& compHits, 
    gdyCompositeHitSet& leftoverHits,
    const QString sectionName, 
    cowMapString2ListInt& sectionNameToHitsMap
);

void kseKFindRegionsMissingSections(
    ptoKPart* part, 
    const QString modelName,
    gdyCompositeHitSet& unassignedHits
);

void kseKCreateSetForElementsMissingSections(
    ptoKPart* part,
    const QString& modelName,
    basNewModel* model
);

void kseKFindDisjointPlyRegions(
    const ptoKPart* part, 
    const QString modelName,
    cowBtreeStringListString& disjointPlies
);