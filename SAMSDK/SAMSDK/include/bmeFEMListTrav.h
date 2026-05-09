#ifndef bmeFEMLISTTRAV_H
#define bmeFEMLISTTRAV_H


// Begin local Includes

#include <omiBlkBitVectTrav.h>
#include <bmeFEMList.h>
#include <bmeMesh.h>

class bmeFEMListTrav : public omiBlkBitVectTrav
{
protected:
    union
    {
        const bmeFEMList* refList;
        const bmeFEMElemList* elemList;
        const bmeFEMFaceList* faceList;
        const bmeFEMEdgeList* edgeList;
    };
    const bmeMesh* refPart; // 88, 11
    const bmeFEMConnect* connectObject; // 96, 12

public:
    bmeFEMListTrav(const bmeFEMList* reflist);

    bmeFEMListTrav(const bmeFEMListTrav& trav);

    virtual ~bmeFEMListTrav();

    bmeFEMListTrav& operator=(const bmeFEMListTrav& trav);

    friend void SetTraverseData(const bmeFEMList* flist,
        bmeFEMListTrav* trav);
};

#endif