/* -*- mode: c++ -*- */
#ifndef brpPDO_h
#define brpPDO_h

// Begin local includes
#include <QString>
#include <omuVarrayInt.h>
#include <omuVarrayPtr.h>
#include <omuTablePtr.h>
#include <omuTableInt.h>
#include <omiIntTablePtr.h>
#include <gdrRenderer.h>
#include <gdrTypes.h>
#include <gdyPDO.h>
#include <g3dTypes.h>
#include <g3dColor.h>
#include <g3dPoint.h>
#include <brpColorGC.h>
#include <sesCPickGC.h>
#include <caxEnum.h>
#include <brpHitRecord.h>

// End local includes

class brpBody;
class brpMask;
class brpMarkVertexGC;
class gdrASelector;
class gdrRenderer;
class gdyCompositeHitSet;
class brpDisplayGeom;
class brpHitRecord;

class gdrDraftGC;
class gdrPaintGC;
class gdrSketchGC;
class gdrASelectGC;

class gslPoint;
class brpDisplayEditor;
class gdyCompositeHit;
class omiBlkBitVect;
class sesCDisplayOptions;

class brpPDO : public gdyPDO 
{
public:
    brpPDO(const brpDisplayGeom*, const brpDisplayEditor*);
    ~brpPDO();

    ///////////////////////////////////////////////////////////////////
    // brpBody management

    void AddBody(const brpBody*);    // Crash if the pid already exists.
    void RemoveBody();
    brpBody* GetBody() const;

    const gdyCompositeHitSet* GetHitSet()const { return selections; }
    gdyCompositeHitSet* GetHitSet() { return selections; }

    ///////////////////////////////////////////////////////////////////
    // Setting display and pick settings using brpColorGC, sesCPickGC

    void SetPickSample(bool = true);
    void SetDisplayInstance(bool tf) { isDisplayInstance = tf; }
    void SetLinkedInstance(bool tf) { isLinkedInstance = tf; }
    void SetExcludedInstance(bool tf) { isExcludedInstance = tf; }
    bool IsDisplayInstance() { return isDisplayInstance; }
    bool IsLinkedInstance() { return isLinkedInstance; }
    bool IsExcludedInstance() { return isExcludedInstance; }

    bool& HasPreviewElements() { return _hasPreviewElements; }
    void SetSeamEdges(const omiBlkBitVect& edges);

    static bool VerifyAndAddCompHit(const gdyCompositeHit* comp, sesCPickGC* gc);

private:
    void ComputePickMaps();    // Called from SetPickGC.

public:

    void SetColorGC(const brpColorGC&);
    const brpColorGC& ColorGC() const;
    brpColorGC& ColorGC();

    ///////////////////////////////////////////////////////////////////
    // Display settings:

    g3dColor HighlightColor(int level) const;

    const brpDisplayGeom* GetDisplayGeom() const { return dispGeom; }

    ///////////////////////////////////////////////////////////////////
    // Coloring commands for regular coloring:
    // Color(): colors given component with given logical regular color.

    void Color(const omuVarrayPtr& comp_array, uint color_num = 0, bool clear_colors = true, bool onlyDisplayed = false);
    void Color(const brpHitRecord& comp, uint color_num = 0, bool onlyDisplayed = false);
    void ClearColors();
    void ClearColor(uint color_num);
    void ClearCompColors(const omuVarrayPtr& comp_array);
    void ClearCompColors(const brpHitRecord& comp);

    // tools to support coloring of the front and back sides of faces
    void SetSidedFace(int faceId, bool tf = true);
    void FlipSidedFace(int faceId, bool tf = true);
    void SetDoubleSidedFace(int faceId, bool tf = true);
    void ClearSidedFaceData();
    bool HasSidedFaceData()const;
    void CollectHighlightedItems(gdyCompositeHitSet& selSet);
    omuVarrayPtr* GetColorComps(uint);
    g3dColor RegularColor(uint) const;
private:
    // Private methods called from the above.
    void PrivateClearColors();
public:

    ///////////////////////////////////////////////////////////////////
    // Access to highlighted entity list.

    virtual void ClearHighlights(int level = -1);
    virtual void Highlight(const brpHitRecord& comp, bool = true,
        int level = 1);
    virtual void HighlightCompHit(const gdyCompositeHit& comp,
        bool = true, int level = 1);

    // Internal use: called from above methods.
private:
    void ComputeWireColors(bool onlyDisplayed = false);
    void ComputeWireColors(brpBody* body, brpMask* mask, uint color, bool onlyDisplayed = false);
    void ComputeFacetColors(bool onlyDisplayed = false);
    void ComputeFacetColors(brpBody* body, brpMask* mask, uint color, bool onlyDisplayed = false);
    void ComputeFacetTranslucency(const brpHitRecord*, bool tl, bool onlyDisplayed = false);
public:

    ///////////////////////////////////////////////////////////////////
    // Access to vertex marking GCs.

    brpMarkVertexGC* GetMarkVertexGC() const;

    ///////////////////////////////////////////////////////////////////
    // Data filtering commands.  [defaults]
    //
    // SetDataFiltering()
    //
    // Setting data filtering to AllData makes all the data available.
    // Setting it to NoData makes nothing display or pick.    [AllData]
    //
    // AddDataFilterComp()
    // RemoveDataFilterComp()
    //
    // The above two methods allow you to specify which components
    // you would like displayed.  The two methods are complements.
    //
    // For example, to make all cells displayable/pickable EXCEPT a
    // given set, you should first call SetDataFiltering(AllData).
    // Then call RemoveDataFilterComp(cell data) for each cell.
    // This method is useful when you need to display everything
    // except a few elements.
    // 
    // To make only some cells displayable/pickable, you should
    // first call SetDataFiltering(NoData), and then repeat the
    // call AddDataFilterComp(cell data) for all the cells
    // as needed.  This method is useful when you need to display
    // only a few elements and turn off everything else.
    //
    // It makes no sense to call RemoveDataFilterComp() when the
    // DataFilterType is NoData.  Conversely, there is no use
    // calling AddDataFilterComp() for AllData.  DO NOT DO THIS;
    // SEVERE TIRE DAMAGE.
    //
    // Default is AllData, so all entities are displayable and
    // pickable.
    //
    // Note: These data filter settings disappear when the PDO is
    // reloaded, so you need to reset them each time.

    enum DataFilterType 
    {
        AllData,
        NoData
    };

private:
    ///// Private methods called from the above.
    const brpMask* GetDataMask() const;
    brpMask* GetDataMask();
    void ComputeDataMask();

    void GetBodyComps(omiBlkBitVect& out,
        brpHitRecord::brpCType, caxGMType = cax_INVALID,
        bool is_ignored_gc = false) const;

    brpMask* GetTranspMask();
    brpMask* GetTranslucMask();
public:
    // this is used in the sctK_BeamFeatureData
    brpMask* GetWireMask();
    //
    brpMask* GetFacetMask();
private:
    const brpMask* GetTranspMask()const;
    const brpMask* GetWireMask()const;
    const brpMask* GetFacetMask()const;
    const brpMask* GetTranslucMask()const;

public:

    ///////////////////////////////////////////////////////////////////
    // Transparency commands.
    //
    // By default, all cells and faces are non-transparent.
    // Every time a new PDO is created (i.e., new geometry is loaded),
    // all faces and cells become non-transparent.  So you need to call
    // the following two methods each time new geometry is loaded.

    void MakeTransparent(uint cellid, caxComponentType);
    void ResetTransparency();


    // Translucency: transluc=1.0 is opaque, =0.0 is transparent
    void SetFaceTranslucency(float transluc, bool setOnAll = true);

public:

    ///////////////////////////////////////////////////////////////////
    // Standard drawing routines:  take into account
    // the currently highlighted entities to draw them in the
    // highlight color.  Use the display flags.

    void VolatileDraft(gdrRenderer&);
    void Draft(gdrRenderer&);
    void DraftSilhouette(gdrRenderer&);
    void DraftWithoutDepth(gdrRenderer&);
    void Paint(gdrRenderer&);
    void VolatilePaint(gdrRenderer&);
    //    void Sketch(gdrRenderer&);
    virtual void DrawHighlights(gdrRenderer&);

    virtual void InvalidateDisplayLists();

private:    // Private methods used from the above public methods.
    void DrawBodyLines(gdrRenderer&, caxGMType = cax_MIXED_GM);
    void DrawBackgroundEdges(gdrRenderer&, caxGMType);
    void DrawVertexBody(gdrRenderer&);
    void DrawBodyFacets(gdrRenderer&);
    void DrawHighlightEdges(int highlightLevel, gdrRenderer&);
    void DrawHighlightVertices(int highlightLevel, gdrRenderer&);
    void DrawHighlightFaces(int highlightLevel, gdrRenderer&);
    void DrawMarkedVertices(gdrRenderer&, brpBody*);
    void DrawNonMeshableEdges(gdrRenderer&, brpBody*);
    void DrawAttachmentPoints(gdrRenderer&, brpBody*);
    void DrawGlyphforTinyEdges(uint edge_id, gdrRenderer& renderer, const omiBlkBitVect*);

    bool Visible(gdrRenderer&, brpBody*);
    void DrawHighlights(gdrRenderer&, int level, const sesCDisplayOptions&);

public:

    // Standard picking routine: 
    // Uses the pick flags, and accumulates the selected entities
    // in the select list.

    void ASelect(gdrASelector&, gdyCompositeHitSet* hitset,
        bool pickMinDimEntity = true, bool deselect = false);

private:    // Private methods used from ASelect().
    bool PickBody();
    void PickRefPoints();
    void PickBodyVertices();
    void PickBodyEdges(caxGMType = cax_INVALID, bool checkIntExt = true, bool reinf = false);
    void PickBodyFaces(caxGMType = cax_INVALID, bool reinf = false);
    void PickBodyCells();
public:

    ///////////////////////////////////////////////////////////////////
    // Lowest-level drawing routines: these simply render as indicated,
    // without taking into account any highlighted entities or flags.

private:
    void RenderBodyFacetLines(gdrRenderer&,
        const omiBlkBitVect*) const;
    void RenderFacetLines(uint face_id,
        gdrRenderer&,
        const omiBlkBitVect*) const;
    void RenderEdgeLines(uint edge_id,
        gdrRenderer&,
        const omiBlkBitVect*) const;

    void RenderSoftEdgeLines(uint edge_id,
        gdrRenderer&) const;


    void RenderFaceLines(uint face_id,
        gdrRenderer&,
        const omiBlkBitVect*) const;
    void RenderFaceFacets(uint face_id,
        gdrRenderer&,
        const omiBlkBitVect* faceBitVector) const;

    void SetRendererCullState();

    void RenderVertexPoint(uint vertex_id, gdrRenderer&) const;
    void RenderPoint(const gslPoint&, gdrRenderer&) const;

    void ClearFaces(omuVarrayPtr& faces);
    void SetFaces(
        const omuVarrayPtr& in_faces,
        omuVarrayPtr& faces
    );

    void ClearMasks();

    gdyCompositeHit* CreateEmptyCompositeHit(gdyCompHitType type,
        int instId,
        bool is_ignored = false);

    void AppendHit(gdyCompositeHit* hit, bool deleteOrig = true);

    brpColorGC color_gc; // 24

    omuTablePtr bodies;    // 5144 pid --> brpBody*
    omuTablePtr facet_maps; // 5176 pid --> brpMask* for facetted drawing
    omuTablePtr wire_maps; // 5208 pid --> brpMask* for wireframe drawing

    omuTablePtr vertex_marks; // 5240 pid --> brpMarkVertexGC*
    omuTablePtr transp_maps;  // 5272 pid --> brpMask* for transparency

    omiIntTablePtr colorcomps; // 5304 color# --> varray of Comp

    omuTablePtr translucmaps;  // 5328 pid --> brpMask* for translucency
    bool hasTranslucency; // 5360
    float translucency; // 5364, 1341

    gdyCompositeHitSet* selections; // 5368, 671 selections made by pdo

    omuVarrayPtr highlight_maps; // 5376 array of brpBitMasks - one for each level
    omuVarrayInt highlight_bodies; // 5408 true/false for each level

    gdrASelector* selector; // 5440, 680
    gdrSketchGC* sketch_gc; // 5448, 681
    gdrPaintGC* paint_gc; // 5456, 682
    gdrDraftGC* draft_gc; // 5464, 683
    gdrASelectGC* aselect_gc; // 5472, 684

    omiBlkBitVect* seamEdges; // 5480, 685

    uint instId; // 5488, 1372
    gdySurfType surfType; //5492, 1373 are we picking surfaces now?
    bool isDisplayInstance; // 5496
    bool isLinkedInstance; // 5497
    bool isExcludedInstance; // 5498
    bool hasReference; // 5499

    const brpDisplayGeom* dispGeom; // 5504, 687 help so that brpHit can display jnum

    DataFilterType data_filter_type; // 5512, 1378
    omuTablePtr datamaps;  // 5520 pid --> brpMask* for data filtering

    bool bSilhouetteOnly;   // 5552 Internal flag to only display silhouette edges.

    const brpDisplayEditor* dispEditor; // 5560, 695 used to access the display group

    bool _deselect; // 5568

    bool _hasPreviewElements; // 5569 does native mesh have preview elements?

    /// bool for each face to indicate if the front/back faces should be
    /// distinguished by color
    omiBlkBitVect* sided_faces; // 5576, 697

    /// bool for each face to indicate if the front/back colors should be
    /// flipped - used only if sided_faces is on for the face
    omiBlkBitVect* flipped_sided_faces; // 5584, 698

    /// bool for each face to indicate if the front and back faces should be
    /// colored with same color (that of front face)
    omiBlkBitVect* double_sided_faces; // 5592, 699

    omiBlkBitVect meshToGeomFaceIds; // 5600
    // highlight display list id
    gdrDLId iHighlight; // 5648, 1412
    gdrDLId iShadeFacets; // 5672, 1418
    gdrDLId iShadeEdges; // 5696, 1424
    gdrDLId iHiddenFacets;
    gdrDLId iHiddenEdges;
    gdrDLId iDraft;
    gdrDLId iDraftSl;

    void DeleteHighlightDL();
    void DeleteShadedDL();
    void DeleteHiddenDL();
    void DeleteDraftDL();
    void DeleteDraftSilDL();

    bool _cullFaces;
    virtual smgScene* GetScene()const;
};

#endif /* brpPDO_h */