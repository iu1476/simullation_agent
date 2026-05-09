/* -*- mode: c++ -*- */
#ifndef bmgMeshEditor_h
#define bmgMeshEditor_h

// Begin local includes

#include <gdyCompositeEditor.h>

#include <bmgPDO.h>
#include <sesCPickGC.h>
#include <bmgDraftGC.h>

#include <omuVarrayPtr.h>
#include <omuVarrayInt.h>

// Forward Declarations

class bmgMeshEditorOptions;
class gdyCompositeHitSet;
class gdyCompositeHit;
class bmgHitRecord;

enum bmgDrawNodeEnm 
{ 
    bmg_NO_NODES, 
    bmg_ALL_NODES, 
    bmg_ORPHAN_NODES, 
    bmg_NATIVE_NODES 
};

class bmgMeshEditor : public gdyCompositeEditor
{
public:

    // Constructor, destructor
    bmgMeshEditor();
    virtual ~bmgMeshEditor();

    // Type access
    const omuAtom& Type() const { return type_atom; }

    // Methods called from gdyEditor
    virtual void LoadPage(uint, const gdyDisplayRep& r, g3dSphere* extent_out);
    virtual void PreviewLoadPage(uint, const gdyDisplayRep& trep, gslBBox* bbox);

    ///////////////////////////////////////////////////////////////////
    // Setting display and pick settings using bmeGC
    void SetDraftGC(const bmgDraftGC&);
    const bmgDraftGC& GetDraftGC() const { return draftGC; }
    virtual void UpdateDisplayOptions(const sesCDisplayOptions& g_o);

    // Interface to highlight a mesh component
    void HighlightMC(const bmgHitRecord&, bool tf = true, uint level = 1);

    // highlight list of nodes or elements from the same page & pid
    void HighlightList(bmeCType BmeType,    // Type: BmeNode or BmeElement
        uint pagenum,       // PageNum
        omuVarrayInt& ids, // List of elem or node ids
        bool tf = true,
        uint level = 1);   // true to highlight false to unhighlight

    void HighlightMesh(uint pagenum, bool tf = true, uint level = 1);
    virtual void HighlightHits(const gdyCompositeHitSet* hitset,
        bool tf, uint level = 1);
    void HighlightSecondaryHits(const gdyCompositeHitSet* hitset,
        bool tf, uint level = 1);
    void HighlightEntity(uint inst_id, bmeCType ctype, uint index,
        bool tf, uint level = 1);

    // update the list of entities to highlight
    // (due to change in display groups, for example)
    virtual void UpdateHighlights(uint instId);

    ///////////////////////////////////////////////////////////////////
    // Standard drawing routines:  

    void Sketch(uint, gdrRenderer&) const;

    void Draft(uint, gdrRenderer&) const;

    void Paint(uint, gdrRenderer&) const;

    virtual void VolatileDraftPage(uint pagenum, gdrRenderer& renderer) const;
    virtual void VolatilePaintPage(uint pagenum, gdrRenderer& renderer) const;
    virtual void PreviewDraftPage(uint pagenum, gdrRenderer& renderer) const;
    virtual void PreviewPaintPage(uint pagenum, gdrRenderer& renderer) const;

    void ASelect(uint, gdrASelector&);
    void DSelect(uint, gdrASelector&);
    void Highlight(uint, gdrRenderer&) const;

    void SetDrawNodeStyle(bmgDrawNodeEnm tag) { draw_node_style = tag; }
    bmgDrawNodeEnm GetDrawNodeStyle() const { return draw_node_style; }

    void SetHighlightAllNodes(bool flag) { highlight_all_nodes = flag; }
    bool GetHighlightAllNodeStatus() const { return highlight_all_nodes; }

    void SetDistinguishBackfaces(bool flag);

    void SetShowMeshStackOrientation(bool flag);

    // test if it is a native mesh
    bool NativeMesh(bmgPDO* pdo) const;
    bool HasNativeNodes(bmgPDO* pdo) const;
    bool HasOrphanNodes(bmgPDO* pdo) const;

    void SetEditorOptions(bmgMeshEditorOptions* options); // Editor will delete this object

    virtual gdyHitRecType HitRecType()const;

    void SetDisplayInstance(int instId, bool tf);
    void SetLinkedInstance(int instId, bool tf);
    void SetExcludedInstance(int instId, bool tf);

    void ClearSidedFaceData();

    // finds if any pdo has sided face data
    bool HasSidedFaceData()const;

private:
    bmgPDO* CreatePDO(uint pagenum, const gdyDisplayRep& rep, gslBBox* bbox);

private:

    omuAtom type_atom;// 1544

    // Display Settings
    bmgDraftGC draftGC; // 1548

    bmgDrawNodeEnm draw_node_style;// 1624, 406
    bool highlight_all_nodes; // 1628

    bmgMeshEditorOptions* editorOptions; //1632, 204

    omiIntTablePtr editor_table; // 1640
};

#endif /* bmgMeshEditor_h */