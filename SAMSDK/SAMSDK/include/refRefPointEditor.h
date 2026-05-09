/* -*- mode: c++ -*- */
#ifndef refRefPointEditor_h
#define refRefPointEditor_h

//
// Begin local includes
//

#include <gdyCompositeEditor.h>

//
// Forward Declarations
//
class refRefPointPDO;
class brpRefHitRecord;
class gdyCompositeHitSet;

class refRefPointEditor : public gdyCompositeEditor
{
public:
    // Constructor, destructor
    refRefPointEditor();
    virtual ~refRefPointEditor();

    // Type access
    const omuAtom& Type() const { return type_atom; }

    // Methods called from gdyEditor
    virtual void LoadPage(
        uint,
        const gdyDisplayRep& r,
        g3dSphere* extent_out
    );

    virtual void PreviewLoadPage(
        uint,
        const gdyDisplayRep& r,
        gslBBox* bbox
    );

    // Display and Pick interface
    virtual void Draft(uint pagenum, gdrRenderer&) const {};
    virtual void Paint(uint pagenum, gdrRenderer&) const {};
    virtual void DraftWithoutDepth(uint pagenum, gdrRenderer&) const;
    virtual void ASelect(uint pnum, gdrASelector&);
    virtual void DSelect(uint pnum, gdrASelector&);
    virtual void Pick(uint pnum, gdrASelector&);

    virtual void PreviewDraftPage(uint instId, gdrRenderer& renderer) const;
    virtual void PreviewPaintPage(uint instId, gdrRenderer& renderer) const;

    // Highlight 
    void HighlightRefPoint(const brpRefHitRecord*,
        bool = true,
        int highlightLevel = 1);

    // Selection manipulation
    brpRefHitRecord* GetSelection(uint index); // Get Nth Selection 1,2,...,N
    void SetPickFeature(bool tf);

    virtual gdyHitRecType HitRecType()const;

private:
    omuAtom type_atom; // 1544
};


#endif /* refRefPointEditor_h */