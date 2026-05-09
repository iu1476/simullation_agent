#ifndef bmeFaceList_h
#define bmeFaceList_h


// Begin local Includes

#include <bmeFEMList.h>

class bmeFEMNodeList;
class bmeFEMElemList;
class bmeFEMEdgeList;

class bmeFEMFaceList : public bmeFEMList
{

public:

    bmeFEMFaceList(const bmeMesh* part) : bmeFEMList(part, bme_FEMList_FACE)
    {}

    bmeFEMFaceList(const bmeFEMFaceList& nlist) : bmeFEMList(nlist)
    {}

    ~bmeFEMFaceList();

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

    void SetStackDirection(const bmeFEMElemList& elist);

    void DumpList() const;

    void SetFree();

    void SetUnique();
    void SetNonUnique();

    inline bool GetFace(uint elemIndex, uint faceIndex) const {
        return GetBit((elemIndex << 3) + faceIndex);
    }

    inline void SetFace(uint elemIndex, uint faceIndex) {
        SetBit((elemIndex << 3) + faceIndex);
    }

    inline void UnsetFace(uint elemIndex, uint faceIndex) {
        UnsetBit((elemIndex << 3) + faceIndex);
    }

    inline uchar GetFaceMask(uint elemIndex) const {
        uint* tmp = GetCell(elemIndex >> 2);
        uint cell = (tmp != 0) ? *tmp : 0;
        return ((cell >> ((elemIndex & 3) << 3)) & 0xff);
    }

    inline void SetFaceMask(uint elemIndex, uchar mask) {
        uint index = elemIndex >> 2; // 4 elements per cell
        uint fc = (elemIndex & 3) << 3; //8 bits per face
        uint* tmp = GetCell(index);
        uint cell = (tmp != 0) ? *tmp : 0;
        cell &= ~(0xff << fc);
        cell |= (mask << fc);
        SetCellBits(index, cell);
    }

    inline void AddFaceMask(uint elemIndex, uchar mask) {
        uint index = elemIndex >> 2; // 4 elements per cell
        uint fc = (elemIndex & 3) << 3; //8 bits per face
        uint* tmp = GetCell(index);
        uint cell = (tmp != 0) ? *tmp : 0;
        cell |= (mask << fc);
        SetCellBits(index, cell);
    }

};

#endif