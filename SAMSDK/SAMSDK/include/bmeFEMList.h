#ifndef bmeFEFEMLIST_H
#define bmeFEFEMLIST_H


// Begin local Includes

#include <omiBlkBitVect.h>

enum bmeFEMListEnm 
{
    bme_FEMList_NODE,
    bme_FEMList_ELEM,
    bme_FEMList_FACE,
    bme_FEMList_EDGE
};

class bmeFEMNodeList;
class bmeFEMElemList;
class bmeFEMFaceList;
class bmeFEMEdgeList;
class bmeMesh;
class bmeElementClass;
class bmeFEMListTrav;

#define BMEFCINDEXTOELEM( fcindex ) ((fcindex)>>3)
#define BMEFCINDEXTOFACE( fcindex ) ((fcindex)&7)
#define BMEELEMFACETOINDEX( elmidx, fcidx ) (((elmidx)<<3) + (fcidx))
#define BMEEDGINDEXTOELEM( edidx ) ((edidx)>>5)
#define BMEEDGINDEXTOFACE( edidx ) (((edidx)&31)>>2)
#define BMEEDGINDEXTOEDGE( edidx ) ((edidx)&3)
#define BMEELEMEDGETOINDEX( elmidx, fcidx, edidx ) (((elmidx)<<5) + ((fcidx)<<2) + (edidx))

class bmeFEMList : public omiBlkBitVect
{

public:
    bmeFEMList(const bmeMesh* part, bmeFEMListEnm typ);

    bmeFEMList(const bmeFEMList& femlist);

    virtual ~bmeFEMList();

    virtual void SetAll() = 0;

    bmeFEMList& operator=(const bmeFEMList& flist);

    bmeFEMList& operator|=(const bmeFEMList& flist);

    bmeFEMList& operator&=(const bmeFEMList& flist);

    bmeFEMList& operator+=(const bmeFEMList& flist) 
    {
        *this |= flist;
        return *this;
    }

    bmeFEMList& operator-=(const bmeFEMList& flist);

    bmeFEMListEnm ListType() const { return listType; }
    uint     EntityCount() const { return BitCount(); }

    virtual bmeFEMNodeList* MakeNodeList(bool& created_new) const = 0;

    virtual bmeFEMElemList* MakeElemList(bool& created_new) const = 0;

    virtual bmeFEMFaceList* MakeFaceList(bool& created_new) const = 0;

    virtual bmeFEMEdgeList* MakeEdgeList(bool& created_new) const = 0;

    virtual bmeFEMList* MakeThisType(const bmeFEMList& flist,
        bool& created_new) const = 0;

    virtual void SetFromNodeList(const bmeFEMNodeList& nlist) = 0;

    virtual void SetFromElemList(const bmeFEMElemList& nlist) = 0;

    virtual void SetFromFaceList(const bmeFEMFaceList& nlist) = 0;

    virtual void SetFromEdgeList(const bmeFEMEdgeList& nlist) = 0;

    virtual void SetToFEMList(bmeFEMList& flist) const = 0;

    virtual void SetFromElemClass(const bmeElementClass&);

    inline const bmeMesh* ListPart() const { return listPart; }

protected:

    bmeFEMListEnm    listType; // 48, 12
    const bmeMesh* listPart; // 56, 7

    friend void SetTraverseData(const bmeFEMList* flist, bmeFEMListTrav* trav);
};

#endif