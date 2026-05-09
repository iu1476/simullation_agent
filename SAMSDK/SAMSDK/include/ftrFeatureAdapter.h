/* -*- mode: c++ -*- */
#ifndef ftrFeatureAdapter_h
#define ftrFeatureAdapter_h

// Begin local includes
#include <omuAtom.h>
#include <omuVarrayPtr.h>

// Forward Declarations

class gdyCompositeEditor;
class ftrFeatureHitRecord;
class gruHitList;
class gdrASelector;
class ftrFeatureList;
class gdyDisplayRep;
class sesCPickGC;

class ftrFeatureAdapter
{
public:
    // Constructor, virtual destructor
    ftrFeatureAdapter(gdyCompositeEditor* g);
    virtual ~ftrFeatureAdapter();

    // Standard Interface for Feature Picking
    virtual void ClearSOL();  // Clear Selections
    virtual uint NumSelections() const;  // Total number of selections
    virtual ftrFeatureHitRecord*
        GetNthFeatureSelection(int = 1) const;
    // ID of Nth selected feature N = 1,2,..,N
    virtual void SetPickFeature(bool) = 0;
    virtual void SetDisplayRep(const gdyDisplayRep*);
    virtual const omuAtom& Type() const = 0;

    // Highlight Feature
    virtual void HighlightFeature(uint feature_id,
        bool highlight = true,
        int highlightLevel = 1) = 0;

    // ASelect methods
    virtual void ASelect(gdrASelector&) const = 0;

    // Access to gdyEditor
    gdyCompositeEditor* GeomEditor(void) const { return geom_editor; }

    // Flag to set picking of first feature (this should actually for a 
    // PickGC since more flags maybe added in future.
    void SetPickFirstFeature(bool tf = true) { can_pick_first_feature = tf; }
    bool CanPickFirstFeature() const { return can_pick_first_feature; }
    void SetPickInstanceFeature(bool tf = true) { can_pick_instance_feature = tf; }
    bool CanPickInstanceFeature() const { return can_pick_instance_feature; }
    void SetFeatureList(const ftrFeatureList* fl) { flist = fl; }
    void SetPickGC(const sesCPickGC& pickGC);
    bool CheckInstanceFeaturePicking(int feat_id) const;

protected:

    bool can_pick_first_feature;  // default = true
    bool can_pick_instance_feature; // default = true
    const ftrFeatureList* flist;

    omuVarrayPtr feathits; // selected Feature Records

    const gdyDisplayRep* dispRep;

    void AppendSelection(uint feature_id);

    // To find if the supplied feature id has already been selected
    bool FindFeatureId(uint feat_id) const;

private:

    gdyCompositeEditor* geom_editor;
};

#endif /* ftrFeatureAdapter_h */