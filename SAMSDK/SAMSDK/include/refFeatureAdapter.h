/* -*- mode: c++ -*- */
#ifndef refFeatureAdapter_h
#define refFeatureAdapter_h

// Begin Local Includes

#include <ftrFeatureAdapter.h>
#include <omuAtom.h>

// Forward Declarations
class refRefPointEditor;
class gdrRenderer;
class gdrASelector;


class refFeatureAdapter : public ftrFeatureAdapter
{
public:

    // Constructor, virtual destructor
    refFeatureAdapter(refRefPointEditor* d);
    virtual ~refFeatureAdapter();

    // ID of Nth selected feature N = 1,2,..,N
    virtual void SetPickFeature(bool);

    // ASelect methods
    virtual void ASelect(gdrASelector&) const;

    // Type access
    const omuAtom& Type() const { return type_atom; }

    // Highlight Feature
    virtual void HighlightFeature(
        uint feature_id,
        bool highlight = true,
        int highlightLevel = 1
    );

    // Access to dtuEditor
    refRefPointEditor* RefPointEditor(void) const;

private:
    omuAtom type_atom;
};

#endif /* refFeatureAdapter_h */