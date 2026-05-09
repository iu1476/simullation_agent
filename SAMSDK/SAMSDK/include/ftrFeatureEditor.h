/* -*- mode: c++ -*- */
#ifndef ftrFeatureEditor_h
#define ftrFeatureEditor_h

// Begin local includes

#include <gdyNonPageGeomEditor.h>
#include <omuVarrayPtr.h>
#include <omuTablePtr.h>
#include <omuVarrayInt.h>
#include <g3dColor.h>

// 
// Forward Declarations
//
class ftrFeature;
class ftrFeatureList;
class ftrFeatureAdapter;
class ftrFeatureHitRecord;
class gdyDisplayRep;
class gruHitList;
class omuAtom;
class sesCPickGC;

class ftrFeatureEditor : public gdyNonPageGeomEditor
{
public:
    // Constructor, destructor
    ftrFeatureEditor();
    virtual ~ftrFeatureEditor();

    // Type access
    const omuAtom& Type() const { return type_atom; }

    // Methods called from gdyEditor
    virtual void Load(const gdyDisplayRep*, g3dSphere* extent_out);
    virtual void Unload(void);

    // Feature Adapter Management
    virtual void AddFeatureAdapter(ftrFeatureAdapter*);
    void GetFeatureAdapterTypes(omuVarrayInt*) const;
    ftrFeatureAdapter* GetFeatureAdapterByType(uint t) const;

    // Feature Editor
    virtual bool IsFeatureEditor() { return false; }

    // Display and Pick interface
    virtual void SetColor(g3dColor&);      // Not implemented
    virtual void Paint(gdrRenderer&) const;
    virtual void Draft(gdrRenderer&) const;
    virtual void ASelect(gdrASelector& as) const;
    virtual void Highlight(gdrRenderer&) const;

    // Highlight interface
    void HighlightFeature(uint feat_id, bool tf = true,
        int highlightLevel = 1);

    // Slave Interfaces (To drive other editors in slave mode)
    void SetPickFeature(bool tf = true);
    void ClearSOL(bool deleteHit = true);

    // Selections
    int NumSelections() { return selections.Length(); }
    ftrFeatureHitRecord* GetSelection(int i)
    {
        return (ftrFeatureHitRecord*)selections[i];
    }

    // Pick first feature 
    void SetPickFirstFeature(bool = true);
    void SetPickInstanceFeature(bool = true);
    void SetFeatureList(const ftrFeatureList* flist);
    void SetPickGC(const sesCPickGC& pickGC);

    //gruHitList methods
    inline gruHitList* HitList() const { return hitList; }
    inline void SetHitList(gruHitList* hl) { hitList = hl; }

private:

    friend class ftrHit;

    ftrFeatureAdapter* GetAdapter(const omuAtom& type)const;
    void ASelectByAdapter(
        gdrASelector& as,
        ftrFeatureAdapter* adapter,
        omuVarrayInt& ids
    ) const;

    // List of ftrFeatureAdapters
    omuTablePtr adapter_table; // 40, omuAtom id --> ftrFeatureAdapter*

    omuAtom type_atom; // 72
    int pick_flags; // 80, 20 Flags for picking
    g3dColor color; // 80 - 92, 20 - 23 color

    // Selected IDs
    omuVarrayPtr selections; // 96

    gruHitList* hitList; // 128, 16

    const ftrFeatureList* flist; // 136, 17
};

#endif /* ftrFeatureEditor_h */