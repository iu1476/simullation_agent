#ifndef bmeFEMNODELIST_H
#define bmeFEMNODELIST_H


// Begin local Includes

#include <bmeFEMList.h>

class bmeFEMElemList;
class bmeFEMFaceList;
class bmeFEMEdgeList;
class bmeMesh;
class omiBlkBitVect;

class bmeFEMNodeList : public bmeFEMList
{

public:

    bmeFEMNodeList(const bmeMesh* part) :
        bmeFEMList(part, bme_FEMList_NODE)
    {}

    bmeFEMNodeList(const bmeFEMNodeList& nlist) : bmeFEMList(nlist)
    {}

    ~bmeFEMNodeList();

    void SetAll();

    inline bool GetNode(uint nodeIndex) const 
    {
        return GetBit(nodeIndex);
    }

    inline void SetNode(uint nodeIndex) 
    {
        SetBit(nodeIndex);
    }

    //Associative methods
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

    void SetFromBlkBitVect(const omiBlkBitVect& bits, bool set_internals);

    void DumpList() const;
};

#endif