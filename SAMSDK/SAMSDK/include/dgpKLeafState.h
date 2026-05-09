/* -*- mode: c++ -*- */
#ifndef dgpKLeafState_h
#define dgpKLeafState_h

//
// SECTION: System includes
//

//
// Begin local includes
//

#include <expLeafState.h>
#include <omiBlkBitVect.h>
#include <omuVarrayInt.h>
#include <cowListInt.h>
#include <bmeFEMNodeList.h>
#include <bmeFEMElemList.h>
#include <bmeFEMFaceList.h>
#include <bmeFEMEdgeList.h>

class dgpKLeaf;
class gdyCompositeHitSet;
class gdyDisplayRep;
class bmeMesh;
class ftrFeatureList;

//
// SECTION: Class definition
//

class dgpKLeafState : public expLeafState
{
public:
    dgpKLeafState(int vp, int instId, const dgpKLeafState* = 0);
    ~dgpKLeafState();

    const omiBlkBitVect& OrigRefPtsBitVect() const { return _origRefPts; }
    const omiBlkBitVect& OrigDatumsBitVect() const { return _origDatums; }
    const omiBlkBitVect& OrigCellsBitVect() const { return _origCells; }
    const omiBlkBitVect& OrigFacesBitVect() const { return _origFaces; }
    const omiBlkBitVect& OrigEdgesBitVect() const { return _origEdges; }
    const omiBlkBitVect& OrigVerticesBitVect() const { return _origVerts; }


    const omiBlkBitVect& ConstGetDisplayVertsBitVect() const { return _displayVerts; }
    const omiBlkBitVect& ConstGetDisplayEdgesBitVect() const { return _displayEdges; }
    const omiBlkBitVect& ConstGetDisplayFacesBitVect() const { return _displayFaces; }
    const omiBlkBitVect& ConstGetDisplayCellsBitVect() const { return _displayCells; }
    const omiBlkBitVect& ConstGetDisplayRefPtsBitVect() const { return _displayRefPts; }
    const omiBlkBitVect& ConstGetDisplayDatumsBitVect() const { return _displayDatums; }
    const bmeFEMNodeList* ConstGetDisplayNodeList() const { return _displayNodes; }
    const bmeFEMElemList* ConstGetDisplayElementList() const { return _displayElements; }
    const bmeFEMFaceList* ConstGetDisplayFaceList() const { return _dispFaceList; }
    const bmeFEMEdgeList* ConstGetDisplayEdgeList() const { return _dispEdgeList; }

    bool DisplayRefPt(int refPtId) const { return _displayRefPts.GetBit(refPtId); }
    bool DisplayDatum(int datumId) const { return _displayDatums.GetBit(datumId); }

    void IntegrateVertsResults(expActionEnm  action);
    void IntegrateEdgesResults(expActionEnm  action);
    void IntegrateFacesResults(expActionEnm  action);
    void IntegrateCellsResults(expActionEnm  action);
    void IntegrateRefPtsResults(expActionEnm  action);
    void IntegrateDatumsResults(expActionEnm  action);
    void IntegrateNodeResults(expActionEnm  action);
    void IntegrateElementResults(expActionEnm  action);
    void IntegrateSurfaceResults(expActionEnm action);
    void IntegrateConstraintResults(expActionEnm action);

    int InstId() const { return _instId; }
    int  ViewportId() const { return _vp; }

    omiBlkBitVect& LeafVert() { return _leafVerts; }
    omiBlkBitVect& LeafEdge() { return _leafEdges; }
    omiBlkBitVect& LeafFace() { return _leafFaces; }
    omiBlkBitVect& LeafCell() { return _leafCells; }
    omiBlkBitVect& LeafRefPt() { return _leafRefPts; }
    bmeFEMNodeList* LeafNode() { return _leafNodes; }
    bmeFEMElemList* LeafElement() { return _leafElements; }

    void AddLeafVert(int vertId) { _leafVerts.SetBit(vertId); }
    void AddLeafEdge(int edgeId) { _leafEdges.SetBit(edgeId); }
    void AddLeafFace(int faceId) { _leafFaces.SetBit(faceId); }
    void AddLeafCell(int faceId) { _leafCells.SetBit(faceId); }
    void AddLeafRefPt(int refPtId) { _leafRefPts.SetBit(refPtId); }
    void AddLeafDatum(int datumIndex) { _leafDatums.SetBit(datumIndex); }
    void AddLeafNode(int nodeIndex) { _leafNodes->SetBit(nodeIndex); }
    void AddLeafNodeList(const omiBlkBitVect* nodes)
    {
        (*_leafNodes).omiBlkBitVect::operator|=(*nodes);
    }
    void AddLeafElement(int meshElemId) { _leafElements->SetBit(meshElemId); }
    void AddLeafElementList(const omiBlkBitVect* elems)
    {
        (*_leafElements).omiBlkBitVect::operator|=(*elems);
    }
    void AddLeafFaceList(int elemId, int faceId) { _leafFaceList->SetFace(elemId, faceId); }
    void AddLeafEdgeList(int elemId, int faceId, int edgeId) { _leafEdgeList->SetEdge(elemId, faceId, edgeId); }

    void RemoveLeafFace(int faceId) { _leafFaces.UnsetBit(faceId); }
    void RemoveLeafEdge(int edgeId) { _leafEdges.UnsetBit(edgeId); }
    void RemoveLeafVert(int vertId) { _leafVerts.UnsetBit(vertId); }

    void LoadDisplayEntitiesFromOrig();

    void InitLeafVert(bool);
    void InitLeafEdge(bool);
    void InitLeafFace(bool);
    void InitLeafCell(bool);
    void InitLeafRefPt(bool);
    void InitLeafDatum(bool);
    void InitLeafNode(bool);
    void InitLeafElement(bool);
    void InitLeafSurface(bool, expActionEnm);

    void AllocLeafElement();
    void AllocLeafNode();

    virtual void ProcessDisplayGroupLeaf(const cowListString&);

    void DetermineActiveEntities();
    void SetDisplayHitSet(gdyCompositeHitSet& hitset) const;
    void PopulateHitSet(gdyCompositeHitSet&) const;

    void UpdateFromDisplayRep(const gdyDisplayRep& rep);

    void AllocSurfLists(const bmeMesh* mesh);
    double TimeStamp()const { return _timeStamp; }
    void UpdateTimeStamp();


private:
    omiBlkBitVect   _origVerts; // 16, 2
    omiBlkBitVect   _origEdges; // 64, 8
    omiBlkBitVect   _origFaces; // 112, 14
    omiBlkBitVect   _origCells; // 160, 20
    omiBlkBitVect   _origRefPts; // 208, 26
    omiBlkBitVect   _origDatums; // 256, 32
    bmeFEMNodeList* _origNodes; // 304, 38
    bmeFEMElemList* _origElements; // 312, 39

    omiBlkBitVect   _displayVerts; // 320, 40
    omiBlkBitVect   _displayEdges; // 368, 46
    omiBlkBitVect   _displayFaces; // 416, 52
    omiBlkBitVect   _displayCells; // 464, 58
    omiBlkBitVect   _displayRefPts; // 512, 64
    omiBlkBitVect   _displayDatums; // 560, 70
    bmeFEMNodeList* _displayNodes; // 608, 76
    bmeFEMElemList* _displayElements; // 616, 77

    omiBlkBitVect   _leafVerts; // 624, 78
    omiBlkBitVect   _leafEdges; // 672, 84
    omiBlkBitVect   _leafFaces; // 720, 90
    omiBlkBitVect   _leafCells; // 768, 96
    omiBlkBitVect   _leafRefPts; // 816, 102
    bmeFEMNodeList* _leafNodes; // 864, 108
    omiBlkBitVect   _leafDatums; // 872, 109
    bmeFEMElemList* _leafElements; // 920, 115

    bmeFEMFaceList* _dispFaceList; // 928, 116
    bmeFEMFaceList* _leafFaceList; // 936, 117
    bmeFEMEdgeList* _dispEdgeList; // 944, 118
    bmeFEMEdgeList* _leafEdgeList; // 952, 119

    int _instId; // 960, 240
    int  _vp; // 964, 241

    double _timeStamp; // 968, 121

    void IntegrateResults(
        expActionEnm action,
        omiBlkBitVect& lhs,
        const omiBlkBitVect& rhs
    );

    void IntegrateLeafState(const dgpKLeafState*);

    void ResetProcessResults();

    void ResetDisplayEntities();
    void ResetMeshDisplayEntities();

    void CleanupProcessResults();
    void CleanupLeafElement();

    void DetermineActiveNodes();

    void SetRefPtIds(const cowListInt& val);
    void SetDatumIds(const omuVarrayInt& val);
    void SetNodeAndElemIds(const bmeMesh*);

    void AddGeometryToElementsLeaf();

    dgpKLeafState(const dgpKLeafState& copy);

    const ftrFeatureList* FeatureList() const;

    bool operator==(const dgpKLeafState& rhs);
    bool operator!=(const dgpKLeafState& rhs);

    dgpKLeafState& operator=(const dgpKLeafState& copy);
};

#endif // #ifndef dgpKLeafState_h