/* -*- mode: c++ -*- */
#ifndef gdyCompositePickStep_h
#define gdyCompositePickStep_h

// Begin local includes

#include <modCStep.h>
#include <g3dTypes.h>
#include <gdyPickStep.h>
#include <gdyCompositeHit.h>
#include <gdyCompositeHitSet.h>
#include <omuTablePtr.h>
#include <cowListString.h>

// End local includes

class modCPromptMethod;
class modCPickMethod;
class modCComboMethod;
class modCButtonMethod;
class modCScalarMethod;
class modCToggleMethod;
class gdyEditor;
class gdyCompositeHit;
class gdySingleCompHit;
class gdyCompositeHitSet;
class gdyCompositeEditor;

class gdyCompositePickStep : public gdyPickStep
{
public:
    gdyCompositePickStep(gdyEditor*,                // Editor 
        int seq = 0,                  // Sequence number
        bool pick_one = false,       // Pick Single 
        bool pick_sample = false);   // Pick sample

    virtual ~gdyCompositePickStep();

    void ClearPickList(bool forPreselect = false);
    int NumPicked() const;

    void SetHighlightHits(bool);
    virtual void ClearHighlights() const;

    gdyCompositeHitSet* InputHitSet() { return inListSet; }
    gdyCompositeHitSet* PickHitSet() { return pickListSet; }
    gdyCompositeHitSet* ExcludeHitSet() { return excludeListSet; }

    //use with care outside derived classes
    //made puclic for easy acces to editors during backup
    const omuTablePtr& EditorTable()const { return editorTable; }

    const gdyCompositeHitSet* ConstInputHitSet() const { return inListSet; }
    const gdyCompositeHitSet* ConstPickHitSet() const { return pickListSet; }
    const gdyCompositeHitSet* ConstExcludeHitSet() const { return excludeListSet; }

    // Interface to enable/disable picking of all picking options
    // Will only leave individual picking enabled
    // If we need to allow picking one or more options, use 
    // one of the interfaces below
    void AllowPickOptions(bool trf);
    void AllowPickFacesByAngle(bool trf); ///< T = enable, F = disable
    void AllowPickFacesByLimitingAngle(bool trf);
    void AllowPickFacesByLayer(bool trf);

    void SetUseByAngle(bool flag) { useByAngle = flag; }
    void SetUseSetPick(bool flag) { pickBySet = flag; }
    bool IsPickBySet() const { return pickBySet; }
    void AllowPickIndividual(bool trf); ///< T = enable, F = disable
    void AllowPickCurvature(bool trf); ///< T = enable, F = disable
    void AllowPickFeatureEdge(bool trf); ///< T = enable, F = disable
    void AllowPickElementsByTopology(bool trf);
    void AllowPickElementFacesByAnalytic(bool trf);
    /// Store the point in global space, where the user picked.
    /// if single-pick step, pick location is always stored, boolean is ignored
    void StorePickLocation(bool tf);

    double FeatureAngle() const { return featureAngle; }

    // for free body diagram
    void SetHiliteFreeBodyElements(bool val) { m_hiliteFreeBodyElements = val; }
    bool HiliteFreeBodyElements() const { return m_hiliteFreeBodyElements; }
    void SetFreeBodyCompositeHitSet(const gdyCompositeHitSet* hitSet);

    // Virtual methods
    virtual void Done(modCMethod*);
    virtual void Cancel();

    // implement in derived classes
    virtual bool MakeNonPickable(const gdyCompositeHitSet* other) { return true; }

    // only make slections in other pickable, exclusive = true means that 
    // only entities in other can be picked 
    virtual bool MakePickable(const gdyCompositeHitSet* other,
        bool exclusive = true) {
        return true;
    }
    void FilterAndHighlight(gdyCompositeHitSet* set, bool tf);

    void setQuikPikItems(const cowListString& items, int selected)
    {
        quikPikItems = items; quikPikSelected = selected;
    }

    void setUseBitVecForDisam(bool val) { useBitVecForDisam = val; }

    void setForDetailPlot(bool val) { forDetailPlot = val; }
    bool isForDetailPlot() const { return forDetailPlot; }

    void AddCompositeHit(const gdyCompositeHitSet& comphit);

    // The initial pick made by the user for 
   // feature angle picking, curvature picking, set picking etc
    gdySingleCompHit* FirstPick() { return firstPick; }

    ////////////////////////////////
    // Utility methods for derived classes:
protected:
    // 
    //
    ////////////////////////////////
    // ReadyToConfirm() is called by gdyCompositePickStep before ConfirmAction
    // ReadyToConfirm() == true means it is OK to call ConfirmAction.
    // This may be overridden by derived classes.  By default, it
    // simply returns true.

    virtual void ConfirmAction(modCPickMethod*) = 0;

    /// Add editor using a lookup string: "brp_DisplayEditor", etc
    void AddEditor(const QString& lookup, gdyCompositeEditor* editor);
    gdyCompositeEditor* GetEditor(const QString& lookup)const;

    bool UseCompositePick() const;

    // flag to indicate that the user - a procedure - set the current filter
    // typically to be specific filter instead of all 
    bool userSetCurrentFilter; // 1600

    ////////////////////////////////////
    // gdyCompositePickStep actions: Select, Append, Remove, Cycle{Forward,Backward},
    // as per modCPickMethod documentation.
    // All except SelectAction and ConfirmAction are optional.

    virtual void SelectAction(modCPickMethod*, bool forPreselect = false);
    virtual void AppendAction(modCPickMethod*);
    virtual void RemoveAction(modCPickMethod*);
    virtual void CycleForwardAction(modCPickMethod*);
    virtual void CycleBackwardAction(modCPickMethod*);
    virtual void CycleDoneAction(modCPickMethod*);

    virtual void Resume();
    virtual void Suspend();
    virtual void Execute(const modCMethodFactory*, modCStepReceiver*);
    virtual void ValueChanged(modCMethod*);

    void UpdateEditorHitLists();

    void UpdateOptionMethod();

    virtual bool ReadyToConfirm() const;

    virtual void ExpandSetPick(const gdyCompositeHitSet* pick,
        gdyCompHitType hit_type,
        gdyCompositeHitSet& expanded_picks,
        bool dragging);

    virtual void ExpandCurvaturePick(const gdyCompositeHitSet* pick,
        gdyCompositeHitSet& expanded_picks,
        bool external,
        bool internal);

    // virtual methods for ExpandFeatureAngle to be implemented in
    // specific steps
    virtual void ExpandFeaturePick(double angle,
        const gdySingleCompHit& single_pick,
        gdyCompHitType hit_type,
        bool useFeatureEdge,
        bool limitingEnabled,
        gdyCompositeHitSet& expanded_picks
    );

    virtual void InputPickToFeatureFaces(double angle,
        bool internal_flag,
        bool external_flag,
        const gdyCompositeHit& comphit,
        bool useFeatureEdge,
        gdyCompositeHitSet& grand_set,
        gdyCompositeHitSet& expanded_pick);

    // virtual to check in_list against selected_list and return any entities
    // which are of lower-dimension and bound those of the selected_set
    virtual void FilterBoundingEntities(
        const gdyCompositeHitSet& in_list,
        const gdyCompositeHitSet& selected_list,
        gdyCompositeHitSet& out_list);

    void CommitPick(bool forPreselect = false);
    bool FeatureAngleEnabled() const { return optionMenuEnabled; }

    void ExecuteAngleMethod();

    void resumeAfterDGUpdate();

    virtual void setQuikPickEntity(int entity);
    virtual void quikPickUndo();
    virtual void quikPickRedo();

    virtual bool RetrieveOASelections();

    virtual void SetupMB3Installers() const;

    void DeleteMethods();

public:
    void AllowUserSetName(bool);
    bool UserSetNameIsAllowed() const;
    bool UserSetNameEnabled() const;
    void SetUserSetName(const QString&);
    QString GetUserSetName() const;
    void UserSetNamePrompt(const QString&);
	bool GetUserSetNameToggleIgnore() const { return isuserSetNameToggleignore; }

private:
    gdyCompositeHitSet* pickListSet; // 1608, 201 composite hits to be held as persistent in the PickStep
    gdyCompositeHitSet* preselectPickList; // 1616, 202 composite hits to be held as persistent in the PickStep
    gdyCompositeHitSet* excludeListSet; // 1624, 203 lower-dimension hits to be excluded from pickListSet 
    gdyCompositeHitSet* inListSet;   // 1632, 204 composite hits from the current aperture to process
    gdySingleCompHit* singleHit;    // 1640, 205 single hit used for disambiguation
    gdyCompositeHitSet* disambFeatures; // 1648, 206 holds feature entities for disambiguation
    gdySingleCompHit* firstPick;       // 1656, 207 used to determine the first pick of feature angle, feature edge, curvature etc
    bool removeAction; // 1664
    // For typing a face angle
    bool angleEntryEnabled; // 1665 face angle enabled
    bool featAngleEnabled;  // 1666 feat angle enabled
    bool angleEntryCommitted; // 1667
    bool expandForAngle; // 1668
    double featureAngle; // 1672, 209
    bool limitingAngleEnabled; // 1680,
    bool analyticEnabled; // 1681
    bool layerEnabled; // 1682
	bool ignoreState;

    int numFaceLayers; // 1684, 421

    modCScalarMethod* angleMethod;      // 1688, 211 feature angle method
	modCToggleMethod* ignoreTMethod;
    modCComboMethod* optionMethod;     // 1696, 212 optional choice method
    modCComboMethod* reinfMethod;      // 1704, 213 reinforcement pick method
    modCComboMethod* quikPikMethod;    // 1712, 214 optional entity choice 
    modCButtonMethod* quikPikUndoMethod; // 1720, 215
    modCButtonMethod* quikPikRedoMethod; // 1728, 216
    modCToggleMethod* userSetNameToggleMethod; // 1736, 217
    modCScalarMethod* setNameMethod; // 1744, 218
    modCPromptMethod* leftBracketMethod; // 1752, 219
    modCPromptMethod* rightBracketMethod; // 1760, 220

    cowListString  quikPikItems;  // 1768 quik pick entities
    int quikPikSelected;  // 1800, 450 selected pick entity
    bool curvaturePickEnabled; // 1804
    bool topologyPickEnabled; // 1805
    bool m_hiliteFreeBodyElements; // 1806

    bool m_userSetNameEnabled; // 1807
    QString m_userSetName; // 1808, 226; 1816, 227
    QString m_userSetNamePrompt; // 1824, 228; 1832, 229
    gdyCompositeHitSet m_freeBodyCompositeHitSet; // 1840

    modCPromptMethod* promptMethod; // 1904, 238
    const modCMethodFactory* myFactory; // 1912, 239

    bool  optionMenuEnabled; // 1920 ///< calculated based on current pick settings
    bool  pickBySet; // 1921
    bool  reinfMenuEnabled; // 1922
    bool  pickReinfGroup; // 1923

    // if true and if option menue is used then the applicable options will 
    // be individually and by angle (not by face angle or by edge angle)
    bool useByAngle; // 1924

    // flag to decide the use of bitVec hit set vs ZSort hit set
    bool useBitVecForDisam; // 1925

    // Table of editors
    omuTablePtr editorTable; // 1928
    bool storePickLocation; // 1960
	bool isuserSetNameToggleignore;


    void CheckPick(modCMethod*);
    void PickForSet(modCPickMethod*, bool forPreselect = false);
    void PickForFeatureAngle(modCPickMethod*, bool forPreselect = false);
    void PickByCurvature(modCPickMethod*, bool forPreselect = false);
    void ExpandFeatureAngle(bool forPreselect = false);
    void ExpandReinfGroup(bool forPreselect = false);
    void ExpandCurvature(bool forPreselect = false);

    void Disambiguate();

    bool SubtractPicks(gdyCompositeHitSet* modifiedSet,
        const gdyCompositeHitSet* constSet);
    void AddPicks(gdyCompositeHitSet* modifiedSet,
        const gdyCompositeHitSet* constSet);

    // highlight for lower-dimensional excluded selections
    void HighlightExclusive(const gdyCompositeHitSet* hitset, bool tf);
    void Highlight(const gdyCompositeHitSet* hitset, bool tf);


    bool forDetailPlot; // 1961
    omiBlkBitVect optionMenuOptions; // 1968, 246
};

#endif /* gdyCompositePickStep_h */