/* -*- mode: c++ -*- */
#ifndef gdyPickStep_h
#define gdyPickStep_h

// An abstract interface for pick step classes conforming to the
// gdyEditor scheme.
// a gdyPickStep does the preliminary work of taking the pick box
// (aperture) and converting it to a gdr_ASelector object to be
// passed to gdyEditor to perform the picking.

// Begin local includes
#include <modCPickStep.h>
#include <g3dTypes.h>
#include <omuPrimStrDictionary.h>
#include <cowListString.h>
#include <sesCPickGC.h>

// End local includes

class modCPickMethod;
class modCButtonMethod;
class modCScalarMethod;
class modCFilterMethod;
class gdyEditor;
class gruHitList;
class gdyCompositeHitSet;

class gdyPickStep : public modCPickStep
{
public:
    gdyPickStep();
    virtual ~gdyPickStep();

    ////////////////////////////////
    // Flags [defaults]
    //
    // PickOne: whether to allow only one entity to be picked.
    // True implies dragging is disabled.  [false]
    //
    void SetPickOne(bool);
    bool PickOne() const;

    // PickSample: whether to return world-coordinate location of each
    // pick.  True implies dragging is disabled. [false]
    //
    void SetPickSample(bool);
    bool PickSample() const;

    // AutoCommit: whether to commit immediately on selection.
    // This flag is used only for PickOne = true.     [false]
    //
    void SetAutoCommit(bool);
    bool AutoCommit() const;

    // UnhighlightOnConfirm: whether to clear highlights when done.
    // This flag is useful for the AutoCommit = true case.    [true]
    //
    void SetUnhighlightOnConfirm(bool);
    bool UnhighlightOnConfirm() const;

    void AllowPickFilters(bool tf = true) { allowPickFilter = tf; }

    // UseOASelections: whether to check the existence and validity of object-
    // action selections upon step execution and use the selections if they are
    // valid.  [true]
    //
    void SetUseOASelections(bool tf) { useOASelections = tf; }
    bool UseOASelections() const { return useOASelections; }

    // OASelectionsUsed: whether the step has retrieved object-action
    // selections and used some or all of the selections.  [false]
    //
    void SetOASelectionsUsed(bool tf) { oaSelectionsUsed = tf; }
    bool OASelectionsUsed() const { return oaSelectionsUsed; }

    // AutoCommitOASelections: whether to commit the step automatically if any
    // valid object-action selections are retrieved.  [true]
    //
    void SetAutoCommitOASelections(bool tf) { autoCommitOASelections = tf; }
    bool AutoCommitOASelections() const { return autoCommitOASelections; }

    // ClearOASelections: whether to clear the object-action selections when
    // done.  [true]
    //
    void SetClearOASelections(bool tf) { clearOASelections = tf; }
    bool ClearOASelections() const { return clearOASelections; }

    // OASelectionsFilter: filter used to retrieve object-action selections.
    // [= PickGC()]
    //
    void SetOASelectionsFilter(const sesCPickGC&);
    const sesCPickGC& OASelectionsFilter() const;

    ////////////////////////////////////
    // Scene manipulation utilities for clients.
    //
    //
    // Refresh the scene's principal entities (principal plane).
    // Calls smg_Scene::Refresh().
    //
    void RefreshScene() const;

    // Refresh the scene's overlay plane ("sketch" plane).
    // Calls smg_Scene::RefreshOverlay().
    //
    void RefreshOverlay() const;


    ////////////////////////////////////
    // Member functions
    //
    // Required interface steps must support.
    //
    virtual void Execute(const modCMethodFactory*, modCStepReceiver*);
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    //
    // Method Receiver interface
    //
    virtual void ValueChanged(modCMethod*);
    virtual void Done(modCMethod*);
    virtual void DirectManipulation(
        modCMethodReceiver::DirectManipReason,
        modCMethod*);


    ////////////////////////////////////
    // gdyPickStep required method: ApplySettings().
    // Derived classes should use this method to apply their
    // pick settings to the appropriate editors, etc.
    // This method is called before performing ASelect.
    //
    virtual void ApplySettings();


    ////////////////////////////////////////////////////////
    // gdyPickStep method optional method: RepopulateHitlist()
    // Derived classes should use this method to convert their
    // selections and put them on the hitlist.
    //
    virtual void RepopulateHitlist() = 0;
    virtual void ClearPickList(bool forPreselect = false) = 0;
    virtual int NumPicked() const = 0;

    // Whether to do initial highlights during selection
    // Useful to get around lack of secondary highlighting 
    // Highlighting level
    void SetHighlightLevel(int level);
    int GetHighlightLevel()const { return pickGC->GetHighlightLevel(); }

    virtual void SetHighlightHits(bool) = 0;

    ////////////////////////////////////
    // gdyPickStep actions: Select, Append, Remove, Cycle{Forward,Backward},
    // as per modCPickMethod documentation.
    // All except SelectAction and ConfirmAction are optional.

    virtual void SelectAction(modCPickMethod*, bool forPreselect = false) = 0;
    virtual void AppendAction(modCPickMethod*) = 0;
    virtual void RemoveAction(modCPickMethod*) = 0;
    virtual void CycleForwardAction(modCPickMethod*) = 0;
    virtual void CycleBackwardAction(modCPickMethod*) = 0;
    virtual void CycleDoneAction(modCPickMethod*) = 0;

    virtual void ConfirmAction(modCPickMethod*) = 0;

    ////////////////////////////////
    // SetGdyEditor() should be called when changing scenes.
    virtual void SetGdyEditor(gdyEditor* e);
    virtual gdyEditor* GdyEditor(void) const;

    ////////////////////////////////
    // call to set an alternative key-in method on this step
    // 
    bool ValueWasKeyedIn() const { return value_keyed_in; }
    void SetValueWasKeyedIn(bool flag) { value_keyed_in = flag; }

    static void UpdateDGSelections(const gdyCompositeHitSet& set);
    static void HighlightDGentities(gdyCompositeHitSet* set, bool tf);
    virtual void FilterAndHighlight(gdyCompositeHitSet* set, bool tf) {}
    static  bool IsCurrentStepValid();
    static const gdyPickStep* GetCurrentStep();

    ////////////////////////////////
    // Utility methods for derived classes:
protected:
    //
    //
    // Call the infrastructure ASelect on the scene.
    bool ASelectScene(g3dApertureTypeEnum a);
    bool DSelectScene(g3dApertureTypeEnum a);
    bool DSelectScene(gruHitList*);

    ////////////////////////////////
    // ReadyToConfirm() is called by gdyPickStep before ConfirmAction.
    // ReadyToConfirm() == true means it is OK to call ConfirmAction.
    // This may be overridden by derived classes.  By default, it
    // simply returns true.

    virtual bool ReadyToConfirm() const = 0;

    //////////////////////////////////
    // To implement an alternative key-in in a derived class, do
    // the following in the derived class:
    // - add private data to store the keyed-in value
    // - implement SetKeyinMethod, which is called in Execute method
    // - implement the StoreKeyinValue, which is called in ValueChanged method
    // of this, Return true if a values was found and stored
    // - implement a method to retrieve the keyed-in value (your choice of 
    //	 interface, call ValueWasKeyedIn to see if there is data to retrieve)
    virtual bool StoreKeyinValue();
    virtual modCScalarMethod* SetKeyinMethod(const modCMethodFactory*);

    void ExecuteFilterMethod(const modCMethodFactory*);
    void ResetFilterMethod();


    static gdyCompositeHitSet* dgHitSet;
    static gdyPickStep* step;
    virtual void VerifyAndAddCompHit(const gdyCompositeHitSet* comp,
        gdyCompositeHitSet& out) {}

    void Initialize(gdyEditor*,                // Editor 
        int seq = 0,                  // Sequence number
        bool pick_one = false,       // Pick Single 
        bool pick_sample = false);   // Pick sample

    // Retrieve object-action selections and use the selections if they exist
    // and are valid.  Return true if this step will use some or all of the
    // selections.  This method is to be implemented by derived classes.
    virtual bool RetrieveOASelections();

    // If DoneOnOASelections() returns true (default) and OASelectionsUsed()
    // also returns true, this class will call Done() in the end of its
    // Execute() method.  If a derived class has code in its Execute() method
    // after calling the base class Execute(), the derived class should
    // probably call SetDoneOnOASelections( false ) and call Done() itself in
    // the end of its Execute().
    void SetDoneOnOASelections(bool tf) { doneOnOASelectionsUsed = tf; }
    bool DoneOnOASelections() const { return doneOnOASelectionsUsed; }

    // create a done button - choice method of 1 - if pick_one is false 
    // user can then terminate picking either by pressing mb2 
    // or pressing done btn
    modCButtonMethod* choiceMethod; // 264, 33
    modCFilterMethod* filter_method; // 272, 34
    bool allowPickFilter; // 280

    bool pick_sample; // 281

    // flag to determine if Done button should be renamed to complete
    bool renameDone; // 282

    // need to know if a value was keyed in by user
    bool value_keyed_in; // 283
    bool disambiguating; // 284
    modCScalarMethod* keyin_method; // 288, 36
    bool cursorSet; // 296

    void DisableDragSelect(bool on_off) { disableDragSelect = on_off; }
    bool IsDragSelectDisabled() const { return disableDragSelect; }

    void restoreCursor();

    bool DisambiguationAllowed()const;

    gdyEditor* gdyeditor; // 304, 38

    // pick settings
    sesCPickGC* mergedPickGC; // 312, 39 merged settings - gets reset for every pick
    sesCPickGC userPickGC_Copy; // 320 system settings


private:
    bool disableDragSelect; // 936
    bool auto_commit; // 937
    bool unhighlight_on_confirm; // 938
    bool initialized; // 939
    bool useOASelections; // 940
    bool oaSelectionsUsed; // 941
    bool autoCommitOASelections; // 942
    bool doneOnOASelectionsUsed; // 943
    bool clearOASelections; // 944
    bool useOASelectionsGC; // 945
    sesCPickGC oaSelectionsGC; // 952

    cowListString buttons;   // 1568 define resource string for done button

    void SetupFilterDict(omuPrimStrDictionary& dict);
};

inline bool gdyPickStep::PickOne() const { return pickGC->PickOne(); }

inline void gdyPickStep::SetPickSample(bool tf) { pick_sample = tf; }

inline bool gdyPickStep::PickSample() const { return pick_sample; }

inline void gdyPickStep::SetAutoCommit(bool tf)
{
    auto_commit = tf; unhighlight_on_confirm = !tf;
}

inline bool gdyPickStep::AutoCommit() const { return auto_commit; }

inline void gdyPickStep::SetUnhighlightOnConfirm(bool tf) { unhighlight_on_confirm = tf; }

inline bool gdyPickStep::UnhighlightOnConfirm() const { return unhighlight_on_confirm; }

#endif /* gdyPickStep_h */
