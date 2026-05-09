/* -*- mode: c++ -*- */

// Begin local includes
#include <cowListListDouble.h>
#include <cowMapString2Int.h>
#include <cowMapString2Double.h>
#include <cowMapString2ListDouble.h>
#include <gdyCompositeHitSetMap.h>
#include <kseCSectionContainer.h>
#include <kmaCMaterialContainer.h>
#include <omuVarrayPtr.h>
#include <utlBtreeString2Ptr.h>
#include <gdyCompositeHit.h>

class ptoKPart;
class ftrPrimaryObject;
class kseCSection;

// Offsets == -FLT_MAX mean a field was used
void sctKSectionInitData(
    const ftrPrimaryObject* po,
    gdyCompositeHitSetMap& compositeHitSetMap,
    kseCSectionContainer& appliedSections,
    cowMapString2Double& offsets,
    cowMapString2Int& useSectionThickness,  // 1 true 0 false
    const int instID = -1
);

bool sctKShowMaterialOrientationsForHitSet(gdyCompositeHitSet& pickedHits);

// Offsets == -FLT_MAX mean a field was used, Off=FLT_MAX is a serious error, check the code
void sctKGetSectionData(
    const QString& iModelName,
    const ftrPrimaryObject* po,
    const gdyCompositeHitSet* hits,
    gdyCompositeHitSetMap& resultHits,
    cowMapString2ListDouble& data,
    cowMapString2Int& oSupportedSections,
    utlBtreeString2Ptr& oTrussBeamSectionNameToPtrData, //key is the section name and value is a Ptr
    bool& oHasCompositeSection,
    bool& oHasEulerianSection,
    bool& oHasGasketBehavior
);

void sctKGetEulerianPartRegion(const ptoKPart* part, omuVarrayPtr& region, bool& okForEulerian);


void sctKDeleteBeamTrussData(utlBtreeString2Ptr& oBeamTrussData);