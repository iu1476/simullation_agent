/* -*- mode: c++ -*- */
#ifndef oslKViewportSelector_h
#define oslKViewportSelector_h


// Begin local includes

//#include <oslKSelector.h>
#include <cowListInt.h>  // temporary code
#include <g3dPoint.h>
#include <g3dPointList.h>
#include <mdmCMouseInfo.h>
//#include <oslKSelections.h>
#include <smgSelectionControl.h>


// Class definition

class oslKViewportSelector // : public oslKSelector
{
public:

    // Constructor.
    oslKViewportSelector() {}

    // Destructor.
    ~oslKViewportSelector();

    // Processes the pick made by the given center point and aperture; returns
    // true if a selection/deselection is made.
    bool Pick(
        int,                        // Viewport ID.
        const g3dPoint &,          // Center point of pick aperture.
        float,                      // Aperture (0.0f to use default aperture).
        int,                        // Button ID.
        int,                        // Modifier key.
        bool = false                // true for pre-selection.
    );

    // Processes the pick made by a bounding box defined by the two given
    // corner (upper-left/lower-right or upper-right/lower-left) points;
    // returns true if a selection/deselection is made.
    bool Pick(
        int,                        // Viewport ID.
        const g3dPoint &,          // 1st corner point of the bounding box.
        const g3dPoint &,          // 2nd corner point of the bounding box.
        int,        // Modifier key.
        bool = false                // true for pre-selection.
    );

    // Processes the pick made by a bounding polygon defined by the given
    // points; returns true if a selection/deselection is made.
    bool Pick(
        int,                        // Viewport ID.
        const g3dPointList &,      // Points defining the bounding polygon.
        int,        // Modifier key.
        bool = false                // true for pre-selection.
    );

    // TEMPORARY API: to be removed once selections are stored in the manager.
    // Highlights object-action selections in all viewports.
    void HighlightSelections();

    // TEMPORARY API: to be removed once selections are stored in the manager.
    // Dehighlights object-action selections in all viewports.
    void DehighlightSelections();

    // TEMPORARY API: to be removed once selections are stored in the manager.
    // Clears object-action selections in all viewports.
    void ClearSelections();

    // TEMPORARY API: maybe removed once selections are stored in the manager.
    // Clears object-action preselection in the specified viewport.
    void ClearPreselection(
        int                         // Viewport ID.
    );

    //
    // virtual oslKSelections & GetCurrentSelection() const;

    //
    // virtual oslKSelections & GetCurrentPreSelection() const;

    //
    // virtual void OnSelectionChanged() const;

protected:

    // Returns the selection action based on the given button ID and modifier
    // key.
    smgSelectionControl::ActionEnum GetAction(
        int,                        // Button ID.
        int         // Modifier key.
    );

    //
    // virtual void ReportSelection();

private:

    // TEMPORARY DATA MEMBER:
    cowListInt viewportIds; // ID's of viewports that may have object-action selections.
};


#endif  // #ifdef oslKViewportSelector_h
