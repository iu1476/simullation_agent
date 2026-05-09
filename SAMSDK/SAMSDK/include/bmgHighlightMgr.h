#ifndef bmgHighlightMgr_h
#define bmgHighlightMgr_h

//Begin Local Includes

#include <bmeFEMListSet.h>
#include <bmgBaseMgr.h>

//End Local Includes

//Forward declarations
class g3dXForm;
class g3dMarker;
class gdyCompositeHit;
class gdrRenderer;
class sesCDisplayOptions;
class bmgShpUserOptions;
class bmeFEMNodeList;
class bmeFEMElemList;
class bmeFEMFaceList;
class bmeFEMEdgeList;

class bmgHighlightMgr : public bmgBaseMgr
{
public:
    //constructor and destructor
    bmgHighlightMgr();
    ~bmgHighlightMgr();

    void Initialize(const bmeMesh* mesh);
    void Initialize(const odmInstance* instance);

    //Highlight Methods
    void SetHighlights(const bmeFEMList& lst, bool tf);
    void SetHighlights(const gdyCompositeHit& comphit, bool tf, const bmeFEMElemList* elems, const bmeFEMFaceList* faces, const bmeFEMEdgeList* edges);
    void SetHighlight(bmeCType ctype, uint index, bool tf, const bmeFEMElemList* elems, const bmeFEMFaceList* faces, const bmeFEMEdgeList* edges);

    void DrawHighlights(const g3dXForm& xform,
        int highlightLevel,
        const sesCDisplayOptions&,
        gdrRenderer& renderer,
        const bmeFEMElemList* elemList,
        const bmeFEMNodeList* nodeList,
        const bmeFEMFaceList* fcList = 0,
        const bmeFEMEdgeList* edList = 0);

    void ClearHighlights();

    void UpdateHighlights() { processHighlights = true; }

    const bmeFEMListSet* GetHighlightSet() const { return femList; }
    const omiBlkBitVect& ConnectorIds() const { return connectorIds; }

    bool HasHighlights() const;

private:
    bmeFEMListSet* femList; // 136, 17
    bool             processHighlights; // 144
    bmeFEMEdgeList* processedEdges; // 152, 19
    bmeFEMNodeList* processedNodes; // 160, 20
    omiBlkBitVect   connectorIds; // 168

    void DrawNodes(gdrRenderer& renderer, g3dMarker& marker);
    void DrawEdges(gdrRenderer& renderer, const bmgShpUserOptions& opts, bool markShort);
};

#endif