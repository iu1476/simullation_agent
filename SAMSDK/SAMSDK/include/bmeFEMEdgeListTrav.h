#ifndef bmeEDGELISTTRAV_H
#define bmeEDGELISTTRAV_H


// Begin local Includes

#include <bmeFEMElComListTrav.h>
#include <bmeFEMEdgeList.h>

class bmeFEMEdgeListTrav : public bmeFEMElComListTrav
{

public:
    bmeFEMEdgeListTrav(const bmeFEMEdgeList* reflist) :
        bmeFEMElComListTrav(reflist, 5) {}
    bmeFEMEdgeListTrav(const bmeFEMEdgeListTrav& trav) :
        bmeFEMElComListTrav(trav) {}

    ~bmeFEMEdgeListTrav();

    inline bool FirstEdge(ElementFaceEdge& elem_edge) 
    {
        uint index;
        bool flag = First(index);
        elem_edge.elemIndex = index >> 5;
        elem_edge.elemFace = (index & 31) >> 2;
        elem_edge.faceEdge = index & 3;
        return flag;
    }

    inline bool FirstEdge(ElementFaceEdge& elem_edge,
        uint& elm_class_idx,
        const bmeElementClass*& cls) 
    {
        Initbme_FEMElComList();
        bool flag = FirstEdge(elem_edge);
        if (flag) cls = GetClassAndIndex(elem_edge.elemIndex,
            elm_class_idx);
        return flag;
    }

    inline bool NextEdge(ElementFaceEdge& elem_edge)
    {
        uint index;
        bool flag = Next(index);
        elem_edge.elemIndex = index >> 5;
        elem_edge.elemFace = (index & 31) >> 2;
        elem_edge.faceEdge = index & 3;
        return flag;
    }

    inline bool NextEdge(ElementFaceEdge& elem_edge,
        uint& elm_class_idx,
        const bmeElementClass*& cls) 
    {
        bool flag = NextEdge(elem_edge);
        if (flag) cls = GetClassAndIndex(elem_edge.elemIndex,
            elm_class_idx);
        return flag;
    }

    inline bool NextClassEdge(ElementFaceEdge& elem_edge,
        uint& elm_class_idx,
        const bmeElementClass*& cls) 
    {
        uint index;
        bool flag = NextClass(index, elm_class_idx, cls);
        elem_edge.elemIndex = index >> 5;
        elem_edge.elemFace = (index & 31) >> 2;
        elem_edge.faceEdge = index & 3;
        return flag;
    }

    bool FirstEdgeMask(uint& elem_index, uint& edge_mask);

    inline bool FirstEdgeMask(uint& elem_index, uint& elmclsidx,
        const bmeElementClass*& cls,
        uint& edge_mask) 
    {
        Initbme_FEMElComList();
        bool flag = FirstEdgeMask(elem_index, edge_mask);
        if (flag) cls = GetClassAndIndex(elem_index, elmclsidx);
        return flag;
    }

    bool NextEdgeMask(uint& elem_index, uint& edge_mask);

    inline bool NextEdgeMask(uint& elem_index, uint& elmclsidx,
        const bmeElementClass*& cls,
        uint& edge_mask) 
    {
        bool flag = NextEdgeMask(elem_index, edge_mask);
        if (flag) cls = GetClassAndIndex(elem_index, elmclsidx);
        return flag;
    }

    bool FirstByEdge(ElementFaceEdge& elem_edge,
        const bmeElementClass* cls,
        bool& have_next);
    bool NextByEdge(ElementFaceEdge& elem_edge);

    bool FirstByEdgeEnd(ElementFaceEdge& elem_edge,
        const bmeElementClass* cls,
        bool& have_next);
    bool NextByEdgeEnd(ElementFaceEdge& elem_edge);

    inline bool GetEdge(ElementFaceEdge& elem_face) const 
    {
        return GetBit((elem_face.elemIndex << 5) +
            (elem_face.elemFace << 2) + elem_face.faceEdge);
    }

    // how many different surface types can be supported on this edge?
    uint NumSurfaces() const;

    bool Is3DShellEdge() const;

    bool IsWireEdge() const;

};

#endif
