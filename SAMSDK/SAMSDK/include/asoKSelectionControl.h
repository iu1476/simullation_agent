/* -*- mode: c++ -*- */
#ifndef asoKSelectionControl_h
#define asoKSelectionControl_h


// Begin local includes

#include <gcuSelectionControl.h>


// Forward declarations

class asoKScene;


// Class definition

class asoKSelectionControl : public gcuSelectionControl
{
public:

    // Constructor.
    asoKSelectionControl(asoKScene& scene);

    // Destructor.
    ~asoKSelectionControl();

    // Sets up the current pick context by merging the given user-specified
    // pick filter with the system pick context; or resets the current pick
    // context to default if no user-specified filter is given.
    virtual void MergePickContext(
        const sesCPickGC*         // User-specified pick filter.
    );
};

#endif  // asoKSelectionControl_h