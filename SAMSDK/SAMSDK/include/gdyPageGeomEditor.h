#ifndef gdyPageGeomEditor_h
#define gdyPageGeomEditor_h

// Begin local includes

#include <omuVarrayInt.h>
#include <omuAtom.h>
#include <gdyGeomEditor.h>
#include <omiIntTableInt.h>

// End local includes

// Forward Declarations
class gdyDisplayRep;
class gdyPDO;
class gslBBox;

class gdyPageGeomEditor : public gdyGeomEditor
{
public:
    // Constructor, virtual destructor
    gdyPageGeomEditor();
    virtual ~gdyPageGeomEditor();

    // Type access
    virtual const omuAtom& Type() const = 0;

    // Type
    virtual bool IsPageGeomEditor() const;
    virtual bool IsCompositeEditor() const;

    // Methods called from gdyEditor
    virtual void LoadPage(uint, const gdyDisplayRep& r, g3dSphere* extent_out) = 0;
    virtual void PreviewLoadPage(uint, const gdyDisplayRep& trep, gslBBox* bbox_out) {};
    virtual void Unload(void) = 0;
    virtual void PreviewUnload(void) {};

    // Display interface: regular display
    virtual void Sketch(uint, gdrRenderer&) const;
    virtual void Draft(uint pagenum, gdrRenderer&) const = 0;
    virtual void DraftSilhouette(uint pagenum, gdrRenderer&) const {};
    virtual void DraftWithoutDepth(uint pagenum, gdrRenderer&) const {};

    virtual void VolatileDraft(omuVarrayInt& regular_pages, omuTableInt& display_flags, gdrRenderer& renderer) const;

    virtual void VolatilePaint(omuVarrayInt& regular_pages, omuTableInt& display_flags, gdrRenderer& renderer) const;

    virtual void PreviewDraft(omuVarrayInt& preview_pages, gdrRenderer& renderer) const;

    virtual void PreviewPaint(omuVarrayInt& preview_pages, gdrRenderer& renderer) const;

    virtual void VolatileDraftPage(uint pagenum, gdrRenderer& renderer) const {}
    virtual void VolatilePaintPage(uint pagenum, gdrRenderer& renderer) const {}
    virtual void PreviewDraftPage(uint pagenum, gdrRenderer& renderer) const {}
    virtual void PreviewPaintPage(uint pagenum, gdrRenderer& renderer) const {}

    virtual void Paint(uint pagenum, gdrRenderer&) const = 0;
    virtual void ASelect(uint pagenum, gdrASelector&) = 0;
    virtual void DSelect(uint pagenum, gdrASelector&);

    // Display interface: displaying highlights.
    // This call comes after the regular display calls for all
    // the pages for all the editors are completed.
    // Caller must make sure that depth buffering is
    // already off.
    // 
    // This ensures that highlights are always visible.
    // 
    virtual void Highlight(uint pagenum, gdrRenderer&) const;
    virtual void PreviewHighlight(uint pagenum, gdrRenderer&) const {}

    // update the list of entities to highlight
    // (due to change in display groups, for example)
    virtual void UpdateHighlights(uint pagenum);

    // support for mgc_MeshDataEditor
    virtual void Update() {};
    virtual void RegisterDisplayEditor(gdyPageGeomEditor*) {};
    virtual void RegisterPrimaryObject(const void*) {};
};

#endif /* gdyPageGeomEditor_h */