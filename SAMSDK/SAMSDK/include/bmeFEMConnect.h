#ifndef bmeFEMConnect_h
#define bmeFEMConnect_h


// Begin local Includes
#include <qglobal.h>
#include <cowListInt.h>
#include <utiCoordCont3D.h>

struct ElementNode
{
    unsigned elemIndex : 25;
    unsigned elemNode : 7;
};

struct ElementFaceEdge
{
    unsigned elemIndex : 26;
    unsigned elemFace : 3;
    unsigned faceEdge : 2;
    unsigned edgeEnd : 1;
};
// Forward declarations
class bmeMesh;
class bmeElementClass;

class bmeFEMConnect
{
public:
    struct ElementNodeCount
    {
        unsigned elemCount : 31;
        unsigned degenFlag : 1;
    };

    bmeFEMConnect(const bmeMesh* part);
    ~bmeFEMConnect();

    uint GetMaxNodeElemCount() const { return maxNodeElemCount; }
    uint GetNodeElemCount(uint nd_index) const
    {
        return (uint)((*elementNodeCounts[nd_index]).elemCount);
    }

    bool GetNodeElemDegenFlag(uint nd_index) const
    {
        return (bool)((*elementNodeCounts[nd_index]).degenFlag);
    }

    void GetNodeElems(uint node_index, uint& count,
        ElementNode* elemnodes) const;

    const ElementNode* NodeElements(uint node_index) const
    {
        return elementNodePtrs[node_index] + 1;
    }

    void GetElementsViaFace(ElementFaceEdge elem_face,
        const bmeElementClass* cls,
        uint& count,
        ElementFaceEdge* conn_elems,
        const bmeElementClass** conn_cls) const;
    void GetElemFacesViaEdge(ElementFaceEdge elem_edge,
        const bmeElementClass* cls,
        uint& count,
        ElementFaceEdge* conn_faces,
        const bmeElementClass** conn_cls,
        bool check_higher_order = false) const;
    void GetElemEdgesViaEdge(ElementFaceEdge elem_edge,
        const bmeElementClass* cls,
        uint& count,
        ElementFaceEdge* conn_faces,
        const bmeElementClass** conn_cls) const;
    void GetElemEdgesViaNode(ElementFaceEdge elem_edge,
        const bmeElementClass* cls,
        uint& count,
        ElementFaceEdge* conn_edges,
        const bmeElementClass** conn_cls) const;

private:
    uint maxNodeElemCount; // 0, 0

    union {
        ElementNode** elementNodePtrs;
        ElementNodeCount** elementNodeCounts;
    }; // 8, 1

    ElementNode* elementNodeData; // 16, 2
    const bmeMesh* refPart; // 24, 3

    ElementNode* tmpCache1; // 32, 4
    ElementNode* tmpCache2; // 40, 5
    ElementNode* tmpCache3;
    ElementNode* tmpCache4;

    uint* nodeCache;
};

#endif