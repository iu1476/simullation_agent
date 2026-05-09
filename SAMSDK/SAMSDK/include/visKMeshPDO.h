/* -*- mode: c++ -*- */
#ifndef visKMeshPDO_h
#define visKMeshPDO_h

// Begin local includes
#include <visKPDOHolder.h>
#include <visKPickMgr.h>

#include <bmgHighlightMgr.h>
#include <odpCOdbPlotOptionsCTX.h>

// Forward Declarations
class bmeFEMListSet;
class visKDisplayGroupInstance;
class odpCDeformedCTX;

class visKMeshPDO : public visKPDOHolder
{
public:
    // Constructor, Destructor
    visKMeshPDO( const visKDisplayGroupInstance *dgInst,
                  visKSceneControl *control,
                  unsigned int mesh_id,
                  unsigned int part_id, 
                  bool connectNodes = false );

    virtual ~visKMeshPDO();

    void HighlightMesh(bool tf, uint level);

    // Picking highlighting methods
    virtual void DrawHighlights(gdrRenderer& renderer, bool ghost);
    virtual void HighlightFEMList(const bmeFEMList &lst,
                                  bool tf, 
                                  int level);
    virtual void HighlightCompHit(const gdyCompositeHit& compHit,
                                  bool tf, 
                                  int level);
    virtual void ClearHighlights(int level) ;
    virtual void CollectHighlightedItems( gdyCompositeHitSet &hitSet );

    const bmeMesh* GetMesh() const { return mesh; };
    void InitializePick();
    void Pick( gdrASelector &as, gdyCompositeHitSet &hitSet );
    void Unpick( gdrASelector &as, gdyCompositeHitSet &hitSet );

    bool GetPickingCoordSettings(float* scale, g3dXForm& pickTransform);

    const odpCOdbPlotOptionsCTX &OdbPlotOptionsCTX() const;

    void SetPickableEdges( bmeFEMEdgeList &edges );
    bool SetFaceNormal( const bmeMesh *mesh,
                        const shpShape *shpPtr,
                        unsigned int fcid,
                        unsigned int edid,
                        const int *elemConn,
                        float *normal,
                        float &normMag ) const;
    
protected:
    // picking methods
    void ApplyFilters();
    void ApplyCut();
    void HighlightARS(gdrRenderer &renderer,
                      const bmeFEMListSet *femList);

    int PlotState() const;
    odpCShpRefinementLevelEnm RefinementLevel() const;

protected:
    bool connectNodes; // 1352
    const odmInstance* m_instance; // 1360£¬ 170
    const bmeMesh *mesh; // 1368, 171
    odpCOdbPlotOptionsCTX odbPlotOptionsCTX; // 1376

    // Picking members
    bmeFEMListSet *femListSet; // 3056£¬ 382 bit lists for masking fem entities
    visKPickMgr pickManager; // 3064 pick manager
    bmgHighlightMgr highlightManager[sesCMAX_HIGHLIGHT_LEVEL]; // 11456, 1432
                                 // picking highlight managers
};

#endif // visKMeshPDO_h

