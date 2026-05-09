#ifndef bmgPickMgr_h
#define bmgPickMgr_h

//begin local includes
#include <bmeFEMConnect.h>
#include <g3dPoint.h>
#include <omuVarrayPtr.h>
#include <bmgBaseMgr.h>

//forward declarations
class sesCPickGC;
class g3dXForm;
class gdrASelector;
class bmeFEMListSet;
class bmeFEMNodeList;
class bmeElementClass;
class gdyCompositeHitSet;
class gdyCompositeHit;
class gdyZsortCompHit;
class sesCDisplayOptions;

#define MX_BUFF_LEN 512

class bmgPickMgr : public bmgBaseMgr
{
public:
    //constructor and destructor
    bmgPickMgr();
    ~bmgPickMgr();

    void Initialize(const bmeMesh* ptr, uint inst_id);
    void Initialize(const odmInstance* ptr);

    void Pick(
        const sesCPickGC& pickgc,
        const g3dXForm& viewtrans,
        gdrASelector& selector,
        const bmeFEMListSet* entityfilter,
        gdyCompositeHitSet& comphitset,
        const sesCDisplayOptions& displayOpt
    );

    int PageId() const { return pageId; }

protected:
    int pageId; // 136, 34
    g3dPoint vertexArray[MX_BUFF_LEN]; // 140

    const bmeFEMListSet* entityFilter; // 8336, 1042
    const sesCPickGC* pickGC; // 8344, 1043
    const g3dXForm* viewTrans;// 8352, 1044
    gdrASelector* pickSelect;// 8360, 1045
    gdyCompositeHitSet* compHitSet;// 8368, 1046
    const sesCDisplayOptions* dispOpt;// 8376, 1047
    bool m_flag; // 8384, todo

    void PickElems();
    void PickReinfElems();
    virtual void PickDatumCsys();

    void AppendHit(gdyCompositeHit* curr_hit, bool delOrig = true);

private:
    bmgPickMgr(const bmgPickMgr&) {}
    bmgPickMgr& operator=(const bmgPickMgr&) { return *this; }

    bool PrePickWithNodes(bmeFEMNodeList& nlist);
    void PickInstances();
    void PickMesh();
    void PickNodes();
    void PickFaces();
    void PickSurfaces();
    void PickEdges();

    void RenderFace(ElementFaceEdge fc, uint classidx, const bmeElementClass* cls);
    void RenderEdge(ElementFaceEdge fc, uint classidx, const bmeElementClass* cls);

    void AddNodeIfPicked(int idx, gdyCompositeHit* curr_hit);

private:
    void GetEdgeFacets(ElementFaceEdge fc, uint classidx, const bmeElementClass* cls, uint&, g3dPoint*);
};

#endif