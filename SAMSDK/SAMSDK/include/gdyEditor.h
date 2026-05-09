/* -*- mode: c++ -*- */
#ifndef gdyEditor_h
#define gdyEditor_h

// Begin local includes

#include <bdoTypes.h>
#include <omuVarrayPtr.h>
#include <omuVarrayInt.h>
#include <omuTablePtr.h>
#include <omuTableInt.h>
#include <omuAtom.h>
#include <omiIntTablePtr.h>
#include <sesCDisplayOptions.h>

#include <g3dSphere.h>
#include <g3dXForm.h>
#include <omiBlkBitVect.h>
#include <gslBBox.h>
#include <gslVector.h>
#include <utlBtreeInt2Int.h>

// End local includes

class gdrRenderer;
class gdrASelector;

class gdyGeomEditor;
class gdyPageGeomEditor;

class gdyAdapter;
class gdyDisplayRep;

class smgScene;
class gdyTransientEditor;
class dgbKDisplayGroupInstance;
class gdyCompositeHitSet;

class gdyEditor
{
public:
    // Constructor, destructor
    gdyEditor(smgScene* s);
    virtual ~gdyEditor();

    // Object management: called from scene.
    virtual bool Load(const gdyDisplayRep& rep);  // load with dummy dtm, geo, and msh lists
    virtual bool Load(
        const gdyDisplayRep& rep,
        const omiBlkBitVect& geoChangedIds,
        const omiBlkBitVect& dtmChangedIds,
        const omiBlkBitVect& mshChangedIds
    );

    bool LoadPageToEditor(const gdyDisplayRep& rep, gdyPageGeomEditor* editor);
    virtual bool PreviewLoad(const gdyDisplayRep& trans_rep);
    virtual void Unload(
        const omiBlkBitVect& geoChangedIds,
        const omiBlkBitVect& dtmChangedIds,
        const omiBlkBitVect& mshChangedIds
    );

    virtual void UnloadAll();
    virtual void PreviewUnload(void);

    void SetShowPreview(bool d) { show_preview = d; }

    void ShowSeeds(bool tf);
    void SetHighlightMeshLast(bool tf) { hilite_mesh_last = tf; }

    void ProcessDisplayOptions();
    void ProcessSetChanges();

    // Access to scene
    smgScene* Scene() const;

    // Access to display group associated with the scene
    void SetDisplayGroup(dgbKDisplayGroupInstance* dg) { dispGrp = dg; }
    const dgbKDisplayGroupInstance* ConstGetDisplayGroup() const;

    // Access to transient editor
    gdyTransientEditor* TransientEditor() const;

    // gdyGeomEditor instance management
    // Note: GetGeomEditor() sorts editors in the order they were added
    // by AddGeomEditor.
    //
    bool  GeomEditorExist(uint i);

    void AddGeomEditor(gdyGeomEditor*);
    uint NumGeomEditors(void) const;
    gdyGeomEditor* GetGeomEditor(uint i) const;
    gdyGeomEditor* GetGeomEditorByType(uint i) const;
    gdyGeomEditor* GetGeomEditorByType(const char*) const;
    void GetGeomEditorTypes(omuVarrayInt* out) const;

    // gdyAdapter instance management
    void AddAdapter(gdyAdapter*);
    gdyAdapter* GetAdapterByType(uint t) const;
    gdyAdapter* GetAdapterByType(const char*) const;
    void GetAdapterTypes(omuVarrayInt* out) const;

    // Extent.
    const g3dSphere& Extent(void) const;
    const gslBBox& TransientBBox(void) const;

    // Drawing: remember to call these in derived classes, too!
    // Pre-selection highlights are drawn here
    void Sketch(gdrRenderer& sketcher);

    void Draft(gdrRenderer& drafter, uint optTS);
    void Paint(gdrRenderer& painter, uint optTS);

    // Volatile drawing
    void VolatileDraft(gdrRenderer& drafter);
    void VolatilePaint(gdrRenderer& painter);

    // Highlighting: even more important to call in derived classes!
    void Highlight(gdrRenderer& renderer);
    void HighlightHits(const gdyCompositeHitSet* hitset,
        bool tf,
        uint level);

    // Clear all highlights - more efficient than relying on repeated
    // calls to each hit destructor
    void ClearAllHighlights();

    // update the list of entities to highlight
    // (due to change in display groups, for example)
    void UpdateHighlights();

    // Draw 2-d text (help text etc)
    void DisplayText(gdrRenderer& renderer);
    void DisableDisplayText(void);

    // Picking
    void ASelect(gdrASelector& aselector);
    void DSelect(gdrASelector& aselector);

    // Update display options.
    void UpdateDisplayOptions(const sesCDisplayOptions& d_o);

    // Display flags
    void SetDisplayGeomEditor(const omuAtom&, bool);
    void SetDisplayGeomEditor(const char*, bool);
    void SetDisplayGeomEditor(const gdyGeomEditor&, bool);
    void SetDisplayPage(uint, bool);
    void SetDefaultDisplayFlags(void);

    // Highlight flags
    void SetHighlightGeomEditor(const omuAtom&, bool);
    void SetHighlightPage(uint, bool);

    // Pick flags
    void SetPickGeomEditor(const omuAtom&, bool);
    void SetPickGeomEditor(const char*, bool);
    void SetPickGeomEditor(const gdyGeomEditor&, bool);
    void SetPickPage(uint, bool);
    void SetDefaultPickFlags(void);

    // Page management: loading and page access.
    uint GetNumPages(void) const;
    uint GetNumPreviewPages() const;
    uint GetPage(uint) const;
    uint GetVisiblePage(uint) const;
    uint GetPreviewPage(uint)const;
    sesCDisplayOptions DispOptions() const { return dispOptions; }

    bool UseDisplayGroupForHighlight()const
    {
        return useDisplayGroupForHighlight;
    }
    void SetDisplayGroupForHighlight(bool tf)
    {
        useDisplayGroupForHighlight = tf;
    }

    bool HighlightOnlyPreselect() const
    {
        return highlightOnlyPreselect;
    }

    void DisplayTS(utlBtreeInt2Int& iDGMap, uint& dgT, uint& optT) const
    {
        iDGMap = instDGMap; dgT = dgTS; optT = optTS;
    }

    void SetDGTimeStamp(utlBtreeInt2Int& iDGMap, uint& dgT)
    {
        instDGMap = iDGMap; dgTS = dgT;
    }

    void FetchHighlightedItems(gdyCompositeHitSet& selSet);

    void SetCutData(bool enable, const gslVector& normal, float pos, bool cap)
    {
        _enableCut = enable; _cutNormal = normal; _cutPos = pos; _drawCutCap = cap;
    }

    void GetCutData(bool& enable, gslVector& normal, float& pos, bool& cap)const
    {
        enable = _enableCut; normal = _cutNormal; pos = _cutPos; cap = _drawCutCap;
    }

protected:

    bool DisplayGeomEditorOn(const omuAtom&) const;
    bool DisplayGeomEditorOn(const char*) const;

    bool HighlightGeomEditorOn(const omuAtom&) const;

    void LoadPage(
        uint, const gdyDisplayRep& rep,
        const omiBlkBitVect& geoChangedIds,
        const omiBlkBitVect& dtmChangedIds,
        const omiBlkBitVect& mshChangedIds
    );

    // Transient pages
    void PreviewLoadPage(uint, const gdyDisplayRep& trep);

    bool PickGeomEditorOn(const omuAtom&) const;
    bool PickGeomEditorOn(const char*) const;

    omiIntTablePtr editor_table;    // 8, omuAtom id --> gdyGeomEditor*
    omuVarrayInt editor_order; // 32, serial number --> omuAtom id
    omuTablePtr adapter_table;   // 64, omuAtom id --> gdyAdapter*
    g3dSphere extent;   // 96
    sesCDisplayOptions dispOptions; //  120

    omuTableInt pick_table;    // 952, omuAtom id --> picking_enabled flag
    omuTableInt display_table; // 984, omuAtom id --> display_enabled flag
    omuTableInt hl_table; // 1016, omuAtom id --> highlight_enabled flag

    omuVarrayInt pages; // 1048
    omuVarrayInt preview_pages; // 1080

    dgbKDisplayGroupInstance* dispGrp; // 1112, 139


private:

    void DraftPage(uint page_num, gdrRenderer& drafter);
    void DraftPageSilhouette(uint page_num, gdrRenderer& drafter);
    void DraftPageWithoutDepth(uint page_num, gdrRenderer& drafter);

    void PaintPage(uint page_num, gdrRenderer& painter);
    void HighlightPage(uint pagenum, gdrRenderer& renderer);
    void ASelectPage(uint page_num, gdrASelector& as);
    void DSelectPage(uint page_num, gdrASelector& as);

    bool DisplayFlag(uint pagenum) const { return display_flags[pagenum]; }
    bool PickFlag(uint pagenum) const { return pick_flags[pagenum]; }
    bool HighlightFlag(uint pagenum) const { return hl_flags[pagenum]; }

    omuTableInt display_flags; // 1120
    omuTableInt hl_flags; // 1144
    omuTableInt pick_flags; // 1176

    bool show_preview; // 1208
    bool hilite_mesh_last; // 1209

    smgScene* scene; // 1216, 152
    gdyTransientEditor* transient_editor; // 1224, 153

    gslBBox	transient_bbox; // 1232

    bool useDisplayGroupForHighlight; // 1328
    bool highlightOnlyPreselect; // 1329

    uint optTS; // 1332, 333
    uint dgTS; // 1336, 334
    utlBtreeInt2Int instDGMap; // 1344

    void BeginClipPlane(gdrRenderer& renderer);
    void EndClipPlane(gdrRenderer& renderer);

    bool _enableCut; // 1360
    gslVector _cutNormal; // 1368, 171
    float _cutPos; // 1400, 350
    bool _drawCutCap; // 1404

};

inline smgScene* gdyEditor::Scene() const 
{ 
    return scene; 
}

inline gdyTransientEditor* gdyEditor::TransientEditor() const
{ 
    return transient_editor;
}

#endif /* gdyEditor_h */
