/* -*- mode: c++ -*- */
#ifndef gcuSelectionControl_h
#define gcuSelectionControl_h


// Begin local includes

#include <gdySelectionControl.h>
#include <bdoTypes.h>


// Forward declarations

class brpDisplayEditor;
class brpHitRecord;
class gcuScene;
class gdyCompositeHit;
class gdyDisplayRep;
class omuPrimTuple;


// Class definition

class gcuSelectionControl : public gdySelectionControl
{
public:

    // Constructor.
    gcuSelectionControl(gcuScene& scene);

    // Destructor.
    ~gcuSelectionControl();

    // Initializes the selection control.
    virtual void Initialize();

    // Applies the picking context.
    virtual void ApplyPickContext();

    // Sets up the current pick context by merging the given user-specified
    // pick filter with the system pick context; or resets the current pick
    // context to default if no user-specified filter is given.
    virtual void MergePickContext(
        const sesCPickGC*         // User-specified pick filter.
    );

    // Returns the current selections that come from the composite hits and
    // match the given filter (picking context).
    virtual gdyCompositeHitSet* GetCompositeHits(
        const sesCPickGC&,        // Picking context used as a filter.
        bool = false                // true to return BitVector composite hits.
    ) const;

    virtual bool CollectContextMenuInfo(const mdmCMouseInfo&);

protected:

    // Returns true if the given geometrical edge composite hit is from an edge
    // that belongs to a wire.
    static bool IsEdgeFromWire(
        const gdyDisplayRep&,     // Display representation.
        const gdyCompositeHit&    // Edge composite hit.
    );

    // Returns true if the given geometrical face composite hit is from a face
    // that belongs to a shell.
    static bool IsFaceFromShell(
        const gdyDisplayRep&,     // Display representation.
        const gdyCompositeHit&    // Face composite hit.
    );

    // Creates and returns a Brp hit record that is equivalent to the given
    // composite hit.
    static const brpHitRecord* CreateBrpHitRecord(
        const gdyCompositeHit&    // Composite hit.
    );

    // Returns the space information of the geometry from which the given
    // geometrical composite hit is generated.
    static bdoSpace GetGeometrySpace(
        const brpDisplayEditor&,  // brpDisplayEditor editor.
        const gdyCompositeHit&    // Composite hit.
    );

    omuPrimTuple* mReturnData;
};


#endif  // gcuSelectionControl_h