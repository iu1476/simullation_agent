#ifndef bmeFEMListSet_h
#define bmeFEMListSet_h


// Begin local Includes

#include <bmeFEMListApp.h>

class bmeFEMListSet
{

public:

    bmeFEMListSet(const bmeMesh* part)
        :   nodeList(part), 
            elemList(part), 
            faceList(part), 
            edgeList(part),
            userCsysList(),
            odbCsysList()
    {}

    bmeFEMListSet(const bmeFEMListSet& listset)
        :   nodeList(listset.nodeList), 
            elemList(listset.elemList),
            faceList(listset.faceList), 
            edgeList(listset.edgeList),
            userCsysList(listset.userCsysList), 
            odbCsysList(listset.odbCsysList)
    {}

    ~bmeFEMListSet() {}

    bmeFEMListSet& operator= (const bmeFEMListSet& listset);

    bmeFEMListSet& operator+=(const bmeFEMListSet& listset);

    bmeFEMListSet& operator-=(const bmeFEMListSet& listset);

    bmeFEMListSet& operator|=(const bmeFEMListSet& listset);

    bmeFEMListSet& operator&=(const bmeFEMListSet& listset);

    bmeFEMListSet& operator+=(const bmeFEMList& inlist);

    bmeFEMListSet& operator-=(const bmeFEMList& inlist);

    bmeFEMListSet& operator|=(const bmeFEMList& inlist);

    bmeFEMListSet& operator&=(const bmeFEMList& inlist);

    void SetAll() { SetAllNodes(); SetAllElems(); SetAllFaces(); SetAllEdges(); }
    void ClearAll() { ClearNodes(); ClearElems(); ClearFaces(); ClearEdges(); ClearCsys(); }

    bmeFEMList& GetFEMList(bmeFEMListEnm listtype);

    void SetNode(uint idx) { nodeList.SetBit(idx); }
    void UnsetNode(uint idx) { nodeList.UnsetBit(idx); }
    bool GetNode(uint idx) const { return nodeList.GetBit(idx); }
    void SetElem(uint idx) { elemList.SetBit(idx); }
    void UnsetElem(uint idx) { elemList.UnsetBit(idx); }
    bool GetElem(uint idx) const { return elemList.GetBit(idx); }
    void SetFace(uint idx, uint fc) { faceList.SetFace(idx, fc); }
    void UnsetFace(uint idx, uint fc) { faceList.UnsetFace(idx, fc); }
    bool GetFace(uint idx, uint fc) const { return faceList.GetFace(idx, fc); }
    void SetEdge(uint idx, uint fc, uint ed) { edgeList.SetEdge(idx, fc, ed); }
    void UnsetEdge(uint idx, uint fc, uint ed) { edgeList.UnsetEdge(idx, fc, ed); }
    bool GetEdge(uint idx, uint fc, uint ed) const { return edgeList.GetEdge(idx, fc, ed); }

    //direct bit indexing
    void SetFace(uint idx) { faceList.SetBit(idx); }
    void UnsetFace(uint idx) { faceList.UnsetBit(idx); }
    bool GetFace(uint idx) const { return faceList.GetBit(idx); }
    void SetEdge(uint idx) { edgeList.SetBit(idx); }
    void UnsetEdge(uint idx) { edgeList.UnsetBit(idx); }
    bool GetEdge(uint idx) const { return edgeList.GetBit(idx); }

    void SetAllNodes() { nodeList.SetAll(); }
    void SetAllElems() { elemList.SetAll(); }
    void SetAllFaces() { faceList.SetAll(); }
    void SetAllEdges() { edgeList.SetAll(); }
    void ClearNodes() { nodeList.Clear(); }
    void ClearElems() { elemList.Clear(); }
    void ClearFaces() { faceList.Clear(); }
    void ClearEdges() { edgeList.Clear(); }
    void ClearCsys() { userCsysList.Clear(); odbCsysList.Clear(); }

    const bmeFEMNodeList& GetNodeList() const { return nodeList; }
    const bmeFEMElemList& GetElemList() const { return elemList; }
    const bmeFEMFaceList& GetFaceList() const { return faceList; }
    const bmeFEMEdgeList& GetEdgeList() const { return edgeList; }
    const omiBlkBitVect& GetUserCsysList() const { return userCsysList; }
    const omiBlkBitVect& GetOdbCsysList() const { return odbCsysList; }
    omiBlkBitVect& GetUserCsysList() { return userCsysList; }
    omiBlkBitVect& GetOdbCsysList() { return odbCsysList; }

private:
    bmeFEMNodeList nodeList; // 0
    bmeFEMElemList elemList; // 64
    bmeFEMFaceList faceList; // 128
    bmeFEMEdgeList edgeList; // 192
    omiBlkBitVect  userCsysList; // 256
    omiBlkBitVect  odbCsysList; // 304
};

#endif