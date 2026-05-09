/* -*- mode: c++ -*- */
#ifndef brpDisplayEditor_h
#define brpDisplayEditor_h

// Begin local includes

#include <brpBody.h>
#include <brpPDO.h>

#include <gdyCompositeEditor.h>
#include <omuTablePtr.h>

class gdrASelector;
class gdrRenderer;
class brpHitRecord;
class gdyCompositeHitSet;

class brpDisplayEditor : public gdyCompositeEditor 
{
public:
    // Constructor, destructor
    brpDisplayEditor();
    ~brpDisplayEditor();

    // Type access
    const omuAtom& Type() const { return typeAtom; }

    // Methods called from gdyEditor
    virtual void LoadPage(uint, const gdyDisplayRep& rep, 
                          g3dSphere* extentout);
    virtual void PreviewLoadPage(uint, const gdyDisplayRep& trep, 
				 gslBBox* bbox);

    // Display interface
    virtual void SetColor(g3dColor&) {}
    virtual void Sketch(uint pagenum, gdrRenderer&) const;
    virtual void DraftSilhouette(uint pagenum, gdrRenderer&) const;
    virtual void DraftWithoutDepth(uint pagenum, gdrRenderer&) const;

    virtual void Draft(uint pagenum, gdrRenderer&) const;
    virtual void Paint(uint pagenum, gdrRenderer&) const;

    virtual void VolatileDraftPage(uint pagenum, 
				   gdrRenderer& renderer) const;
    virtual void VolatilePaintPage(uint pagenum, 
				   gdrRenderer& renderer) const;
    virtual void PreviewDraftPage(uint pagenum, gdrRenderer& renderer) const;
    virtual void PreviewPaintPage(uint pagenum, gdrRenderer& renderer) const;

    virtual void ASelect(uint pagenum, gdrASelector&);
    virtual void DSelect(uint pagenum, gdrASelector&);

    // Special pick method for use by bgmFeatureAdapter class.
    virtual void Pick(uint pagenum, gdrASelector&) ; 

    // Modifying pick and display settings using brpColorGC, PickGC
    brpColorGC GetColorGC()const;
    void SetColorGC(const brpColorGC&);
    void ResetColorGCOnPDOs();
    void ResetColorGCOnPDO(int instId);
    
    // Modifying the marking of vertices.
    // This has to be re-done every time pages are reloaded.
    void SetMarkVertices(bool tf);    // All = true, none = false.

    void SetNonMeshableEdges(bool tf) { drawTinyNonMeshableEdges = tf; }
    bool DrawNonMeshableEdges() const { return drawTinyNonMeshableEdges; }

    
    // Highlight a geometric component
    void HighlightGC(const brpHitRecord&, bool tf = true, int level=1);
    
    // Selected objects
    brpHitRecord* GetSelection(uint) const;  // Get i-th selected object.

    virtual gdyHitRecType HitRecType()const;

    void SetDisplayInstance(int instId, bool tf);

	void SetLinkedInstance(int instId, bool tf);

	void SetExcludedInstance(int instId, bool tf);

    // clear data set on each pdo about back/front faces
    void ClearSidedFaceData();

    // finds if any pdo has sided face data
    bool HasSidedFaceData()const;
    
private:
    void SelectAction(uint pagenum, 
		      gdrASelector& selector, 
		      bool pickMinDimEntity,
		      bool deselect);

    void DrawBodyLines(const brpBody*, gdrRenderer&) const;
    void PickBodyEdges(uint pagenum, const brpBody*, gdrASelector&) const;
    void PickBodyFaces(uint pagenum, const brpBody*, gdrASelector&) const;

    brpPDO* CreatePDO(uint pagenum, const gdyDisplayRep& rep,
                       gslBBox* bbox);

private:
    omuAtom typeAtom; // 1544
    brpColorGC colorGC; // 1548
    bool drawTinyNonMeshableEdges; // 6668
};



#endif /* brpDisplayEditor_h */


