#ifndef bmeFEELEMLIST_H
#define bmeFEELEMLIST_H


// Begin local Includes

#include <bmeFEMList.h>

class bmeFEMNodeList;
class bmeFEMFaceList;
class bmeFEMEdgeList;
class omiBlkBitVect;

class bmeFEMElemList : public bmeFEMList {

public:

    bmeFEMElemList(const bmeMesh* part) :
        bmeFEMList(part, bme_FEMList_ELEM)
    {}

    bmeFEMElemList(const bmeFEMElemList& nlist) :
        bmeFEMList(nlist)
    {}

    ~bmeFEMElemList();

    void SetAll();

    inline bool GetElement(uint elemIndex) const 
    {
        return GetBit(elemIndex);
    }

    inline void SetElement(uint elemIndex) 
    {
        SetBit(elemIndex);
    }

    // associative methods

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

    void SetFromElemClass(const bmeElementClass&);

    void FilterByDimension(bool zero_d, bool one_d,
        bool two_d, bool three_d);

    void SetFromBlkBitVect(const omiBlkBitVect* const* elemDispList,
        bool surf_elems,
        bool unsupp_elems,
        bool internal_elems);

    void DumpList() const;
};

#endif