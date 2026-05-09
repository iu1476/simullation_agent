/* -*- mode: c++ -*- */
#ifndef smgSelectionControl_h
#define smgSelectionControl_h


// Begin local includes
#include <g3dPoint.h>
#include <g3dPointList.h>
#include <omuVarrayPtr.h>
#include <sesCPickGC.h>


// Forward declarations

class mdmCMouseInfo;
class smgScene;


// Class definition
// Note: This class uses terms "pick(s)" and "selection(s)" in the names of its
//       methods and data members.  "Picks" are generally related to picking
//       actions in the associated viewport.  "Selections" generally refers to
//       the selections shown by the associated scene and can be made by
//       picking or by other means.

class smgSelectionControl
{
public:

    // Enum for selection actions.
    enum ActionEnum
    {
        NONE,       // No operation to be performed.
        SELECT,     // Replace current selections with the selected objects.
        APPEND,     // Add the selected objects to current selections.
        REMOVE,     // Remove the selected objects from current selections.
        MB3_SELECT  // Replace current selections with the selected objects if
                    // the latter is a not subset of the former.  No change is
                    // made to the current selections if otherwise.
    };

    // Constructor.
    smgSelectionControl(
        smgScene& scene            // Associated scene.
    );

    // Destructor.
    virtual ~smgSelectionControl();

    // Returns the associated scene.
    smgScene& GetScene() { return m_scene; }

    // Initializes the selection control.
    virtual void Initialize() = 0;

    // Returns true if the selection control should decide whether object-
    // action selection is enabled, ignoring the global selection setting.
    virtual bool CanOverwriteGlobalControl() const;

    // Returns true if selection is currently enabled.
    virtual bool IsSelectionEnabled() const;

    // Returns true if the rubber band selection is currently enabled.
    bool IsRubberBandEnabled() const { return m_rubberBandEnabled; }

    // Returns the pick context that is set programmatically.
    const sesCPickGC& GetSystemPickContext() const { return m_sysPickGC; }
    sesCPickGC& GetSystemPickContext() { return m_sysPickGC; }

    // Returns the current pick context that accounts for both the user-
    // specified pick filter as well as the "system" pick context.
    const sesCPickGC& GetPickContext() const { return m_pickGC; }

    // Sets up the current pick context by merging the given user-specified
    // pick filter with the system pick context; or resets the current pick
    // context to default if no user-specified filter is given.
    virtual void MergePickContext(
        const sesCPickGC*         // User-specified pick filter.
    );

    // Applies the current pick context.
    virtual void ApplyPickContext() = 0;

    // Returns the default aperture for picking by a single (center) point.
    virtual float GetDefaultPickAperture() const;

    // Processes the pick made by the given center point and aperture; returns
    // true if a selection/deselection is made.
    virtual bool Pick(
        const g3dPoint&,          // Center point of pick aperture.
        float,                      // Aperture (0.0f to use default aperture).
        ActionEnum,                 // Action flag.
        bool = false                // true for pre-selection.
    );

    // Processes the pick made by a bounding box defined by the two given
    // corner (upper-left/lower-right or upper-right/lower-left) points;
    // returns true if a selection/deselection is made.
    virtual bool Pick(
        const g3dPoint&,          // 1st corner point of the bounding box.
        const g3dPoint&,          // 2nd corner point of the bounding box.
        ActionEnum,                 // Action flag.
        bool = false                // true for pre-selection.
    );

    // Processes the pick made by a bounding polygon defined by the given
    // points; returns true if a selection/deselection is made.
    virtual bool Pick(
        const g3dPointList&,      // Points defining the bounding polygon.
        ActionEnum,                 // Action flag.
        bool = false                // true for pre-selection.
    );

    // Returns the number of current selections.
    virtual int GetNumSelections() const = 0;

    // Returns the current selections.
    virtual omuVarrayPtr& GetSelections() = 0;

    // Highlights the current selections.
    virtual void HighlightSelections(
        bool                            // true/false = highlight/dehighlight.
    ) = 0;

    // Clears the current selections.
    virtual void ClearSelections() = 0;

    // Clears the current preselection.
    virtual void ClearPreselection();

    // Processes the final drag of the selected objects (if any); returns true
    // if any object is dragged.
    virtual bool BeginDrag(const mdmCMouseInfo&);

    // Processes the continuous drag of the selected objects.
    virtual void Drag(const mdmCMouseInfo&);

    // Processes the final drag of the selected objects.
    virtual void EndDrag(const mdmCMouseInfo&);

    // Processes the pick and invokes the default action of the selected object
    // (if any); returns true if an object is selected and its default action
    // is to be invoked.
    virtual bool InvokeDefaultAction(const mdmCMouseInfo&);

    // Collects the information needed for the context menu to be posted;
    // returns true if a context menu is to be posted.
    virtual bool CollectContextMenuInfo(const mdmCMouseInfo&);

protected:

    // Sets a flag to indicate whether the rubber band selection is currently
    // enabled.
    void SetRubberBandEnabled(bool enabled)
    {
        m_rubberBandEnabled = enabled;
    }

    // Sets a flag to indicate whether the latest pick is for pre-selection.
    void SetProcessingPreselection(bool forPreselect)
    {
        m_forPreselect = forPreselect;
    }

    // Returns true if the latest pick is for pre-selection.
    bool IsProcessingPreselection() const { return m_forPreselect; }

    // Sets a flag to indicate what the current selection action is.
    void SetProcessingAction(ActionEnum action) { m_action = action; }

    // Returns the flag for the current selection action.
    ActionEnum GetProcessingAction() const { return m_action; }

    // Updates the current selections.
    virtual bool UpdateSelections() = 0;

    // Returns the highlight level for highlighting selections.
    int GetHighlightLevel() const
    {
        return m_sysPickGC.GetHighlightLevel();
    }

    // Data members.
    smgScene& m_scene;      // 8, 1 Associated scene.
    sesCPickGC m_sysPickGC;  // 16 System pick context.
    sesCPickGC m_pickGC;     // 632 Current pick context.
    bool m_rubberBandEnabled; // 1248 true if the rubber band selection is enabled.
    bool m_forPreselect;      // 1249 true if the latest pick is for pre-selection.
    ActionEnum m_action;      // 1252, 313 Flag for the current selection action.
    g3dPoint m_center; // 1256, 314 todo, check
};

#endif  // smgSelectionControl_h