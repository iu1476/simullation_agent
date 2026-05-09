/* -*- mode: c++ -*- */
#ifndef gdySelectionControl_h
#define gdySelectionControl_h


// Begin local includes

#include <smgSelectionControl.h>

#include <cowListString.h>
#include <gdyCompositeHitSet.h>
#include <gruHitList.h>
#include <omuTablePtr.h>


// Forward declarations

class gdyBaseScene;
class gdyBitVecCompHit;
class gdyCompositeEditor;
class gdyCompositeHitSet;
class gdyGeomEditor;
class sesCPickGC;


// Class definition

class gdySelectionControl : public smgSelectionControl
{
public:

    // Constructor.
    gdySelectionControl(
        gdyBaseScene& scene        // Associated scene.
    );

    // Destructor.
    ~gdySelectionControl();

    // Initializes the selection control.
    virtual void Initialize();

    // Sets up the current pick context by merging the given user-specified
    // pick filter with the system pick context; or resets the current pick
    // context to default if no user-specified filter is given.
    virtual void MergePickContext(
        const sesCPickGC*         // User-specified pick filter.
    );

    // Applies the picking context.
    virtual void ApplyPickContext();

    // Sets the specified editor to be pickable or non-pickable.
    bool SetEditorPickable(
        const QString&,         // Editor name.
        bool                        // true/false for pickable/non-pickable.
    );

    // Returns the number of the current selections.
    virtual int GetNumSelections() const;

    // Returns the current selections.
    virtual omuVarrayPtr& GetSelections();

    // Returns all the composite hits stored in the current selections.
    const gdyCompositeHitSet& GetAllCompositeHits() const
    {
        return m_chSelections;
    }

    // Returns the composite hits stored in the current selections that match
    // the given filter (picking context).
    virtual gdyCompositeHitSet* GetCompositeHits(
        const sesCPickGC&,        // Picking context used as a filter.
        bool = false                // true to return BitVector composite hits.
    ) const;

    // Adds the given composite hits to the current selections.
    virtual void AddCompositeHits(
        const gdyCompositeHitSet&,// Hits to be appended.
        bool = true                 // true to highlight the new selections.
    );

    // Replaces all the composite hits stored in the current selections with
    // the given composite hits.
    virtual void ReplaceCompositeHits(
        const gdyCompositeHitSet&,// Hits to replace the current ones.
        bool = true                 // true to highlight the new selections.
    );

    // Returns all the hit-list hits stored in the current selections.
    const gruHitList& GetAllHitList() const
    {
        return m_ghSelections;
    }

    // Returns the hit-list hits stored in the current selections that match
    // the given filter (picking context).
    virtual gruHitList* GetHitList(
        const sesCPickGC&         // Picking context used as a filter.
    ) const;

    // Appends the given hit-list hits to the current selections.
    virtual void AddHitList(
        const gruHitList&,        // Hits to be appended.
        bool = true                 // true to highlight the new selections.
    );

    // Replaces all the hit-list hits stored in the current selections with the
    // given hits.
    virtual void ReplaceHitList(
        const gruHitList&,        // Hits to replace the current ones.
        bool = true                 // true to highlight the new selections.
    );

    // Highlights or dehighlights the current selections.
    virtual void HighlightSelections(
        bool                        // true/false to highlight/dehighlight.
    );

    // Clears the current selections.
    virtual void ClearSelections();

    // Clears the current preselection.
    virtual void ClearPreselection();

protected:

    // Specifies all the editors that can be used for selections.
    bool SetEditors(
        const cowListString&      // Editor names
    );

    // Updates the current selections.
    virtual bool UpdateSelections();

    // Adds a set of picks to another set; returns true if any picks are added
    // to that other set.
    virtual bool AddPicks(
        const gdyCompositeHitSet&,// Picks to be added to the other set.
        gdyCompositeHitSet&       // Picks to be modified.
    );

    // Adds a list of picks to another list; returns true if any picks are
    // added to that other list.
    virtual bool AddPicks(
        const gruHitList&,        // Picks to be added to the other list.
        gruHitList&               // Picks to be modified.
    );

    // Subtracts a set of picks from another set; returns true if any picks are
    // removed from that other set.
    virtual bool SubtractPicks(
        const gdyCompositeHitSet&,// Picks to be removed from the other set.
        gdyCompositeHitSet&       // Picks to be modified.
    );

    // Subtracts a list of picks from another list; returns true if any picks
    // are removed from that other list.
    virtual bool SubtractPicks(
        const gruHitList&,        // Picks to be removed from the other list.
        gruHitList&               // Picks to be modified.
    );

    // Highlights or dehighlights the given picks.
    virtual void HighlightPicks(
        const gdyCompositeHitSet&,// Picks to be highlighted/dehighlighted.
        bool,                       // true/false to highlight/dehighlight.
        bool                        // true for pre-selection.
    );

    // Highlights or dehighlights the given picks.
    virtual void HighlightPicks(
        gruHitList&,              // Picks to be highlighted/dehighlighted.
        bool,                       // true/false to highlight/dehighlight.
        bool                        // true for pre-selection.
    );

    // Inspects all the ZSort composite hits from a given composite hit set and
    // appends the closest hit and, if any, other special hits as Single 
    // composite hits to another given composite hit set; retuns the number of
    // hits appended to that other set.
    int RetrieveZSortHits(
        const gdyCompositeHitSet&,// Hit set from which ZSort hits are inspected.
        gdyCompositeHitSet&       // Hit set to be appended.
    );

    // Refreshes the associated scene.
    void RefreshScene();

    // Updates the current selections based on the result of an MB3 pick.
    void UpdateSelectionsForMB3Click(
        bool&,         // Set to true if current composite hits are changed.
        bool&          // Set to true if current hit-list hits are changed.
    );

    // Casts the given editor object pointer to a gdyCompositeEditor object
    // pointer and returns the cast pointer; returns 0 if the given pointer
    // does not point to a gdyCompositeEditor object.
    static gdyCompositeEditor* CompositeEditorCast(gdyGeomEditor*);

    // Returns a composite hit containing one single hit from the given
    // composite hit.  The type of the returned composite hit is the same as
    // that of the given one.
    static gdyCompositeHit* GetSingleHit(gdyCompositeHit&);

    // Creates and returns a BitVector composite hit that is equivalent to the
    // given composite hit.
    static gdyBitVecCompHit* CreateBitVectorHit(gdyCompositeHit&);

    // Returns true if the type of the composite hits can be treated as
    // surfaces.
    static bool IsHitTypeForSurfaces(gdyCompositeHit&);

    // Returns true if the given composite hit set contains the given composite
    // hit.
    static bool ContainsHit(const gdyCompositeHitSet&, const gdyCompositeHit&);

    // Returns true if the given hit list contains the given hit-list hit.
    static bool ContainsHit(const gruHitList&, const gruHitList::Hit&);

    // Data members.
    omuTablePtr m_editorTable;             // 1272 Editors used for selections.
    gdyCompositeHitSet m_chSelections;     // 1304 Current selections from composite hits.
    gdyCompositeHitSet m_chPreselections;  // 1368 Current pre-selections from composite hits.
    gdyCompositeHitSet m_chTransientPicks; // 1432 Latest composite-hit picks.
    gruHitList m_ghSelections;             // 1496 Current selections from hit list.
    gruHitList m_ghPreselections;          // 1544 Current pre-selections from hit list.
    gruHitList m_ghTransientPicks;         // 1592 Latest hit-list picks.
    // gdyViewportPick m_selections;       // Current selections.  NYI
};

#endif  // gdySelectionControl_h