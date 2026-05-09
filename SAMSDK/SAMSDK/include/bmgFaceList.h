/* -*- mode: c++ -*- */
#ifndef bmgFaceList_h
#define bmgFaceList_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <omiBlkBitVect.h>

#include <bmeTypes.h>
#include <bmgFaceDataList.h>
#include <bmeFEMElemList.h>
#include <bmeFEMFaceList.h>

//
// SECTION: Forward declarations
//
class bmeMesh;
class g3dVector;

//
// SECTION: Class definition for bmgFaceList
//

class bmgFaceList
{
public:
    static bmgFaceList* ConstructObject(const bmeMesh& mesh,
        const bmeFEMElemList* elemDispList,
        const bmeFEMFaceList* flist = 0,
        bool track_surfs = false);


    bmgFaceList(const bmeMesh& mesh,
        bool track_surfs);

    // This constructor uses a copy of the given face list
    bmgFaceList(const bmeFEMFaceList&,
        bool track_surfs = false);

    ~bmgFaceList();

    const bmgFaceDataList* FaceDataList() const { return faceDataList; }

    const bmeFEMFaceList* FEMFaceList() const { return faceList; }

    int NumFaces() const { return numFaces; }
    unsigned int ModifyCount() const { return modifyCount; }

    bool ClassHasAssocSurface(int classIndex) const
    {
        return classHasAssocSurfaces ?
            classHasAssocSurfaces->GetBit(classIndex) :
            false;
    }
    bool FaceHasAssocSurface(int elemIndex, int faceIndex) const
    {
        return hasAssocSurfaces ? hasAssocSurfaces->GetFace(elemIndex, faceIndex) : false;
    }

    bmeFace GetFace(int index) const
    {
        return faceDataList->GetFace(BMEFCINDEXTOELEM(index), BMEFCINDEXTOFACE(index));
    }

    const g3dVector* GetNormal(int index) const
    {
        return faceDataList->GetFaceNormal(BMEFCINDEXTOELEM(index), BMEFCINDEXTOFACE(index));
    }

    const g3dVector* GetNormal(int elemindex, int faceindex) const
    {
        return faceDataList->GetFaceNormal(elemindex, faceindex);
    }

    const omiBlkBitVect* ClassAssocSurfaceList() const
    {
        return classHasAssocSurfaces;
    }

    const bmeFEMFaceList* AssocSurfaceList() const
    {
        return hasAssocSurfaces;
    }

    bmgFaceList& operator|=(const bmgFaceList& rhs);

private:
    void ConstructData(const bmeFEMElemList* elemDispList,
        const bmeFEMFaceList* faceDispList);

    void ConstructAssocSurfs(const bmeFEMElemList*);

    // Reference to part object
    const bmeMesh& mesh; // 0, 0
    int  numElementClass; // 8, 2
    int  numFaces; // 12, 3
    unsigned int modifyCount;// 16, 4

    // bmgFaceDataList class to hold face data
    bmgFaceDataList* faceDataList; // 24, 3
    bmeFEMFaceList* faceList; // 32, 4, list for traversal

    bool trackSurfaces; // 40
    omiBlkBitVect* classHasAssocSurfaces; // 48, 6
    bmeFEMFaceList* hasAssocSurfaces; // 56, 7

};

#endif // bmgFaceList_h