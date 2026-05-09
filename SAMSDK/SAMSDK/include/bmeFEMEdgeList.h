#ifndef bmeEDGELIST_H
#define bmeEDGELIST_H


// Begin local Includes

#include <bmeFEMList.h>

class bmeFEMNodeList;
class bmeFEMElemList;
class bmeFEMFaceList;

class bmeFEMEdgeList : public bmeFEMList {

public:

    bmeFEMEdgeList(const bmeMesh* part) :
        bmeFEMList(part, bme_FEMList_EDGE)
    {}

    bmeFEMEdgeList(const bmeFEMEdgeList& nlist) : bmeFEMList(nlist)
    {}

    ~bmeFEMEdgeList();

    //
    // pure virtual methods of bmeFEMList
    //
    void SetAll();


    //associative methods
    bmeFEMNodeList* MakeNodeList(bool& created_new) const;

    bmeFEMElemList* MakeElemList(bool& created_new) const;

    bmeFEMFaceList* MakeFaceList(bool& created_new) const;

    bmeFEMEdgeList* MakeEdgeList(bool& created_new) const;

    bmeFEMList* MakeThisType(const bmeFEMList& flist,
        bool& created_new) const;

    void SetFromNodeList(const bmeFEMNodeList& nlist);

    void SetFromElemList(const bmeFEMElemList& nlist);

    void SetFromFaceList(const bmeFEMFaceList& nlist);

    void SetFromEdgeList(const bmeFEMEdgeList& nlist);

    void SetToFEMList(bmeFEMList& flist) const;

    void DumpList() const;

    //
    // Methods specific to the bmeFEMEdgeList
    //
    void SetOrphan();

    void SetUnique();

    void SetNonUnique();

    inline bool GetEdge(uint elemIndex, uint faceIndex,
        uint edgeIndex) const {
        return GetBit((elemIndex << 5) + (faceIndex << 2) + edgeIndex);
    }

    inline void SetEdge(uint elemIndex, uint faceIndex,
        uint edgeIndex) {
        SetBit((elemIndex << 5) + (faceIndex << 2) + edgeIndex);
    }

    inline void UnsetEdge(uint elemIndex, uint faceIndex,
        uint edgeIndex) {
        UnsetBit((elemIndex << 5) + (faceIndex << 2) + edgeIndex);
    }

    inline uint GetEdgeMask(uint elemIndex) const {
        uint* tmp = GetCell(elemIndex);
        return (tmp != 0) ? *tmp : 0;
    }

    inline void SetEdgeMask(uint elemIndex, uint mask) {
        SetCellBits(elemIndex, mask);
    }

    inline void AddEdgeMask(uint elemIndex, uint mask) {
        AddCellBits(elemIndex, mask);
    }

};

#endif