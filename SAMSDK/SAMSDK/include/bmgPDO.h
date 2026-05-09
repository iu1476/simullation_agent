/* -*- mode: c++ -*- */
#ifndef bmgPDO_h
#define bmgPDO_h

// A bmgPDO is a light-weight display agent that can be bound to a 
// set of bmeMesh's. 
// There is a PDO for each page and only one mesh per page. 

// Begin local includes

#include <omuVarrayInt.h>
#include <omuTablePtr.h>
#include <omuVarrayPtr.h>


#include <g3dTypes.h>
#include <g3dColor.h>
#include <g3dPoint.h>
#include <gdrRenderer.h>
#include <sesCDisplayOptions.h>
#include <bmgDraftGC.h>
#include <bmeTypes.h>
#include <QString>
#include <bmgPickMgr.h>
#include <bmgHighlightMgr.h>
#include <gdyPDO.h>

// Forward Declarations

class bmgMeshDO;
class bmgDisplayMesh;
class bmeMesh;
class gdrASelector;
class gdrRenderer;
class gruHitList;
class bmgHitRecord;
class g3dVector;
class bmeFEMElemList;
class bmeFEMFaceList;
class bmeFEMEdgeList;
class bmeFEMNodeList;
class bmgFaceList;
class bmgEdgeList;
class shpShape;
class bmeElementClass;
class gdyCompositeHit;
class gdyCompositeHitSet;
class bmgMeshEditor;
class bmgElemColorTable;
class smgScene;

//
// Class definition
//

class bmgPDO : public gdyPDO
{

public:

    ///////////////////////////////////////////////////////////////////
    // Constructor, Destructor
    //
    bmgPDO(const bmgDisplayMesh*, const bmgMeshEditor*);
    virtual ~bmgPDO();

    ///////////////////////////////////////////////////////////////////
    // Setting display and pick settings using bmeGC

    void SetDraftGC(const bmgDraftGC&);
    const bmgDraftGC& GetDraftGC()const { return draftGC; }
    void SetFeatureAngle(float);
    void SetElemColorTable(bmgElemColorTable*);
    bmgElemColorTable* SwapElemColorTable(bmgElemColorTable*);
    bmgElemColorTable* ElemColorTable() const { return _elemColorTable; }

    ///////////////////////////////////////////////////////////////////
    // Access to highlighted entity list.

    void ClearHighlights(int level);
    void HighlightEntity(bmeCType ctype, uint index, bool tf, uint level);
    void HighlightMesh(bool tf, uint level);
    void HighlightCompHit(const gdyCompositeHit& comphit, bool tf, int level);
    // set and retreive flags that drives the all node draw and highlight 
    // display option   
    void SetDrawAllNodes(bool flag);
    bool GetDrawAllNodeStatus() const { return draw_all_nodes; }

    ///////////////////////////////////////////////////////////////////
    // Standard drawing routines:  take into account
    // the currently highlighted entities to draw them in the
    // highlight color.  Use the display flags.

    void Draft(gdrRenderer&);
    void Paint(gdrRenderer&);
    void VolatileDraft(gdrRenderer&);
    void VolatilePaint(gdrRenderer&);
    void Pick(gdrASelector&, gdyCompositeHitSet& hitset);
    void Unpick(gdrASelector&, gdyCompositeHitSet& hitset);

    void DrawHighlights(gdrRenderer&);
    void HighlightDragConstraint(gdrRenderer& r);

    void UpdateHighlights();
    void CollectHighlightedItems(gdyCompositeHitSet& selSet);
    ///////////////////////////////////////////////////////////////////
    // Other access methods.
    //
    const bmeMesh* GetMesh() const;
    const bmgMeshDO* MeshDO() const { return meshDO; }

    bool IsDisplayInstance()const { return isDisplayInstance; }
    void SetDisplayInstance(bool tf) { isDisplayInstance = tf; }

    bool IsLinkedInstance()const { return isLinkedInstance; }
    void SetLinkedInstance(bool tf) { isLinkedInstance = tf; }

    bool IsExcludedInstance()const { return isExcludedInstance; }
    void SetExcludedInstance(bool tf) { isExcludedInstance = tf; }

    bool IsSubstructure()const { return isSubstructure; }
    void SetSubstructure(bool tf) { isSubstructure = tf; }

    // tools to support coloring of the front and back sides of faces
    void SetSidedFace(int faceId, bool tf = true);
    void FlipSidedFace(int faceId, bool tf = true);

    // call following in addition to SetSidedFace
    void SetDoubleSidedFace(int faceId, bool tf = true);

    void ClearSidedFaceData();
    bool HasSidedFaceData()const;

    /// Translucency: transluc=1.0 is opaque, =0.0 is transparent
    void SetFaceTranslucency(float transluc);

    virtual void InvalidateDisplayLists();

    static bool VerifyAndAddCompHit(const gdyCompositeHit* comp, sesCPickGC* gc);

private:
    void ClearOrphanEntities();

private:
    bmeFEMNodeList* GetOrphanNodes();
    bmeFEMFaceList* GetOrphanElemFaces();
    bmeFEMEdgeList* GetOrphanElemEdges();
    // Draw Labels
    void DrawNodeLabels(gdrRenderer&, bool shaded = false) const;
    void DrawElemLabels(gdrRenderer&, bool shaded = false) const;

    // Private draw method
    void DrawMesh(gdrRenderer& r, bool inWireFrame, bool singleColor = false);
    void DrawMeshVisibleEdges(gdrRenderer&, const bmeFEMEdgeList*);
    void DrawMeshEdgeStrips(gdrRenderer& renderer, bool inWireFrame);
    void DrawFilledMesh(gdrRenderer&);
    void DrawFilledMesh(gdrRenderer&, const bmgFaceList*) const;
    void DrawNodes(gdrRenderer&);
    void ApplyFilters();
    const bmeFEMEdgeList* GetDrawEdges(gdrRenderer&);
    void FreeTempEdgeLists();

    bool NonDefaultDisplayGroup(const bmeMesh* mesh, int pagenum)const;

    bool Visible(gdrRenderer&);

    // Display Settings
    bmgDraftGC draftGC; // 24

    // Pick Settings
    bool        bPicking; // 100

    uint pagenum; // 104, 26

    float save_feature_angle; // 108, 27
    bmgElemColorTable* _elemColorTable; // 112, 14
    bmgElemColorTable* _flippedElemColorTable; // 120, 15

    bmgMeshDO* meshDO; // 128, 16 mesh display object

    const bmgMeshEditor* meshEditor; // 136, 17

    // data arrays
    g3dPoint* VertexArray; // 144, 18
    g3dVector* NormalArray; // 152, 19
    g3dColor currentColor; // 160, 40; 164, 41; 168, 42; 172, 43

    // Temporary allocated lists
    bmeFEMEdgeList* _tmpFEMEdgeList; // 176, 22
    bmgEdgeList* _tmpEdgeList; // 184, 23

    bmeFEMNodeList* orphanNodes; // 192, 24
    bmeFEMFaceList* orphanElemFaces; // 200, 25
    bmeFEMEdgeList* orphanElemEdges; // 208, 26

    // cache for speed
    void SetCurrentElement(const bmeMesh*, uint elemIndex) const;
    uint currentElementIndex; // 216, 54
    const shpShape* currentShape; // 224, 28
    const bmeElementClass* currentClass; // 232, 29
    const int* currentConnect; // 240, 30

    bool draw_all_nodes; // 248
    bmeFEMListSet* femListSet; // 256, 32 bit lists for masking fem entities
    bool isDisplayInstance; // 264
    bool isLinkedInstance; // 265
    bool isExcludedInstance; // 266
    bool isSubstructure; // 267

    /// bool for each elem face to indicate if the front/back faces should be
    /// distinguished by color
    bmeFEMFaceList sided_faces; // 272

    /// bool for each elem face to indicate if the front/back colors should be
    /// flipped - used only if distinguish_backfaces is on for the face
    bmeFEMFaceList flipped_sided_faces; // 336

    /// bool for each face to indicate if the front and back faces should be
    /// colored with same color (that of front face)
    bmeFEMFaceList double_sided_faces; // 400

    const bmeFEMEdgeList* drawEdgeList; // 464, 58


    /// Translucency: transluc=1.0 is opaque, =0.0 is transparent
    bool hasTranslucency; // 472
    float translucency; // 476, 119

    //////////////////
    // Hidden
    bmgPDO(const bmgPDO&);
    bmgPDO& operator=(const bmgPDO&);
    int operator==(const bmgPDO&) const;
    int operator!=(const bmgPDO&) const;

    bmgDisplayMeshDelta* displayMeshDelta; // 488, 61

    bmgPickMgr pickManager; // 512
    bmgHighlightMgr highlightManager[sesCMAX_HIGHLIGHT_LEVEL]; // 8904

    gdrDLId iHighlight; // 11064, 2766
    gdrDLId iShadeFacets; // 11088, 2772
    gdrDLId iShadeEdges; // 11112, 2778
    gdrDLId iHiddenFacets; // 11136, 2784
    gdrDLId iHiddenEdges; // 11160, 2790
    gdrDLId iDraft; // 11184, 2796, 1398

    void DeleteHighlightDL();
    void DeleteShadedDL();
    void DeleteHiddenDL();
    void DeleteDraftDL();

    virtual smgScene* GetScene()const;

    // Updates the passed in color to the display instance color
    // if it is a display instance and if no color coding has
    // been applied
    bool UpdateForDisplayOrLinkedInstance(g3dColor&);
    bmgDraftGC ModifyDraftGC(gdrRenderer& renderer);
};

#endif /* bmgPDO_h */