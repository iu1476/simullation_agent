/* -*- mode: c++ -*- */
#ifndef visKSelectionControl_h
#define visKSelectionControl_h


// Begin local includes

#include <gdySelectionControl.h>


// Forward declarations

class visKScene;
class omuPrimitive;


// Class definition

class visKSelectionControl : public gdySelectionControl
{
public:

    // Constructor.
    visKSelectionControl(visKScene& scene);

    // Destructor.
    ~visKSelectionControl();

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

    virtual bool CollectContextMenuInfo(const mdmCMouseInfo&);

private:
    omuPrimTuple* mreturnData;
};


#endif  // visKSelectionControl_h