/* -*- mode: c++ -*- */
#ifndef dgpKDGToolseth
#define dgpKDGToolseth

//
// Begin Local Includes
//
#include <omiSingleton.h>

#include <dgpKPytModule.h>
#include <dgpKModeFactory.h>
#include <gdyCompositeHitSet.h>
#include <gdyCompositeHit.h>
#include <omuPrimType.h>
#include <cowList.h>
#include <omuPrimList.h>
#include <dgbCEnums.h>

//
// SECTION: Forward Declarations
//
class  modCMode;
class  dgbKToolsetClient;
class  gdyCompositeHitSet;

//
// SECTION: Class definition
//

class dgpKDGToolset : public omiSingleton<dgpKDGToolset>
{
    friend class omiSingleton<dgpKDGToolset>;
    dgpKDGToolset();

public:
    ~dgpKDGToolset();

    //
    // Get Python module of the toolset
    //
    pyoModule* PytModule() { return  pytModule; }

    // Add/remove clients. Return code indicates success/failure.
    bool AddClient(dgbKToolsetClient* client);

    dgbKToolsetClient* GetClient(omuObjectToDisplayTypeEnm type);
    bool RemoveClient(omuObjectToDisplayTypeEnm type);

    // interface for picking expression
    void ClearPickingExpression() { pickingExpression = omuPrimList(0); }
    void SetPickingExpression(const omuPrimList& pickExp, bool fromOA = false)
    {
        pickingExpression = pickExp; picksFromOASel = fromOA;
    }
    const omuPrimList& GetPickingExpression() const
    {
        return pickingExpression;
    }
    bool GetPicksFromOASelectionsFlag() const { return picksFromOASel; }
    void SetPickingType(dgbCSelectTypeEnm seltyp) { pickingType = seltyp; }
    dgbCSelectTypeEnm GetPickingType() const { return pickingType; }

    // Save previous selection for later repopulation
    void CacheSelections(const gdyCompositeHitSet* hits);
    const gdyCompositeHitSet* GetCachedHitSet() const { return &cachedHitSet; }

    void ClearCachedSelections();

    static void GetExpressionHits(omuPrimList& exp,
        gdyHitRecType hrtyp,
        gdyCompHitType hittype,
        gdyCompositeHitSet* hitSet);

    void Clear(omuObjectToDisplayTypeEnm type);

private:

    dgpKPytModule* pytModule; // 0, 0python module
    dgpKModeFactory factory; // 8

    // the current picking expression
    // maps strings (part instance ids)
    // to string lists (selected faces/nodes/elems exp list)
    omuPrimList pickingExpression; // 16

    gdyCompositeHitSet cachedHitSet; // 192
    dgbCSelectTypeEnm  pickingType; // 256
    bool picksFromOASel;  // 260 true if the current picking expression is based on picks acquired from object-action selections
};

#endif  // #ifdef dgpKDGToolseth