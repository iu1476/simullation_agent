/* -*- mode: c++ -*- */
#ifndef rgnKSelectSetStep_h
#define rgnKSelectSetStep_h

//
// Begin Local Includes
//
#include <cowListString.h>
#include <gdyCompositeHitSet.h>
#include <modCDialogStep.h>
#include <omuVarrayPtr.h>
#include <rgnCRegionType.h>
#include <rgnKTypes.h>

//
// Forward Declarations.
//
class ftrFeatureList;
class gdyEditor;
class gcuScene;
class modCMethod;
class rgnKRegion;

//
// Class definition
//
class rgnKSelectSetStep : public modCDialogStep
{
public:
    ///
    // Constructs rgnKSelectStep object.
    //
    rgnKSelectSetStep(
        int seqNum,
        rgnCRegionTypeEnum regionType,
        gcuScene* scene,
        bool allowed_on_linked_part = false,
        bool single_select = false
    );

    ///
    // Destructs rgnKSelectStep object.
    //
    virtual ~rgnKSelectSetStep();

    ///
    // Executes the step.
    //
    virtual void Execute(const modCMethodFactory* methodFactory, modCStepReceiver* stepReceiver);

    virtual void Cancel();

    ///
    // Sets the highlight level.
    //
    // highlightLevel - Highlight level.
    //
    inline void SetHighlightLevel(int highlightLevel)
    {
        m_highlightLevel = highlightLevel;

    } // SetHighlightLevel

    ///
    // Sets unhighlight on confirm flag.
    //
    inline void SetUnhighlightOnConfirm(bool qUnhighlight)
    {
        m_unhighlight_on_confirm = qUnhighlight;

    } // SetUnhighlightOnConfirm


    inline void SetHighlightSurfaceEntities(bool qUnhighlight)
    {
        m_HighlightSurfaceEntities = qUnhighlight;
    }

    ///
    // Returns unhighlight on confirm flag.
    //
    inline bool UnhighlightOnConfirm()const
    {
        return m_unhighlight_on_confirm;

    } // UnhighlightOnConfirm

    //
    // Allow or disallow sets/surfaces with native mesh entities
    //
    void SetNativePickPermission(bool tf);

    ///
    // Gets the selected regions.
    //
    const omuVarrayPtr& GetSelections();

    void GetSelectedRegions(cowListInt&, cowListString&);

    ///
    // Gets the selected regions as composite hits.
    //
    const gdyCompositeHitSet* GetCompositeHits();

    ///
    // Gets temporary command string
    //
    QString GetTempCommandString() const;

    ///
    // Gets command string.
    //
    QString GetCommandString() const;

    ///
    // Shows the selected region.
    //
    // editor   - Editor to highlight/unhighlight.
    // eRefresh - Enum to refresh the scene.
    //
    virtual void ShowRegion(gdyEditor* editor, rgnKDoRefreshEnm eRefresh = rgnK_Refresh);

    ///
    // Unhighlights the region.
    //
    // editor   - Editor to unhighlight the region.
    // eRefresh - Enum to refresh the scene.
    //
    virtual void Unhighlight(gdyEditor* editor, rgnKDoRefreshEnm eRefresh = rgnK_Refresh);

    ///
    // Highlights the region.
    //
    // editor   - Editor to highlight the region.
    // eRefresh - Enum to refresh the scene.
    //
    virtual void Highlight(gdyEditor* editor, rgnKDoRefreshEnm eRefresh = rgnK_Refresh);

    ///
    // Clears the highlights.
    //
    virtual void ClearHighlights() const;

    ///
    // Checks if regions exists.
    //
    inline bool RegionsExist()
    {
        return (m_regionsExist) ? true : false;

    } // RegionsExist

    ///
    // Checks if eligible regions exist.
    //
    inline bool EligibleRegionsExist()
    {
        return (m_eligibleRegionsExist) ? true : false;

    } // EligibleRegionsExist

    ///
    // Pick the sets containing only single entity.
    //
    // qPickOne - "True" to allow eligible sets containing only single entity,
    //            otherwise "False".
    //
    void SetPickOne(bool qPickOne);

    ///
    // Gets the selected region.
    //
    rgnKRegion GetSelectedRegion() const;

    ///
    // Sets the default GUI data.
    //
    void SetDefaultGuiData(const cowListString& names = cowListString());

    ///
    // Sets by pass surface side step flag.
    //
    void BypassSurfaceSideStep(bool qByPassSideStep)
    {
        m_bypassSideStep = qByPassSideStep;

    } // BypassSurfaceSideStep

        ///
    // Gets the region for the given name.
    //
    // regionType - Type of region.
    // name       - Name of the region.
    // ownerName  - List of owner names.
    //
    rgnKRegion GetRegion(
        int regionType,
        const QString& name,
        cowListString& ownerNames
    ) const;


private:
    ///
    // Collects all the regions.
    //
    void CollectRegions();

    ///
    // Sorts region by names.
    //
    // eligNames   - Eligible set names.
    // eligTypes   - Eligible set types.
    // sortedName  - Sorted set names.
    // sortedTypes - Sorted set types.
    //
    void SortByNames(const cowListString& eligNames,
        const cowListString& eligTypes,
        cowListString& sortedNames,
        cowListString& sortedTypes);

    ///
    // owner_flist    - Owner feature list.
    // set_ids        - List of set ids.
    // regionType     - Type of region.
    // accessor_flist - Accessor feature list.
    // instId         - Instance identifier.
    // eligNames      - Eligible set names.
    // eligTypes      - Eligible set types.
    //
    int CountNumEligibleSets(const ftrFeatureList* flist,
        cowListInt& set_ids,
        rgnCRegionTypeEnum     regionType,
        const ftrFeatureList* accessor_flist,
        int                     instId,
        cowListString& eligNames,
        cowListString& eligTypes);

private:
    gcuScene* m_scene; // 456, 57
    rgnCRegionTypeEnum m_eRegionType; // 464, 116

    const ftrFeatureList* m_flist; // 472, 59

    bool m_unhighlight_on_confirm; // 480

    cowListInt m_hilightedSetType; // 488
    cowListString m_hilightedSetNames; // 520

    //
    // Flags to check for existence of regions and pop-up an error
    // form instead of the RegionListForm
    //
    bool m_eligibleRegionsExist; // 552
    bool m_regionsExist; // 553

    cowListString m_eligibleSetNames; // 560
    cowListString m_eligibleSetTypes; // 592

    omuVarrayPtr m_hitArray; // 624
    gdyCompositeHitSet m_tmpHitSet; // 656

    int m_highlightLevel; // 720, 180

    bool m_allowNativeMesh; // 724

    ///
    // Flag to allow to select sets containing single entity.
    //
    bool m_qPickOne; // 725

    ///
    // Flag to indicate if the GUI data has been populated or not.
    //
    bool m_qPopulated; // 726

    // Allows sided selection to be delegated elsewhere
    bool m_bypassSideStep; // 727

    // Flag to indicate whether execute gets called
    bool cancelCalled; // 728

    bool m_SingleSelect; // 729

    bool m_HighlightSurfaceEntities; // 730

}; // Class rgnKSelectSetStep

#endif  // #ifdef rgnKSelectSetStep_h