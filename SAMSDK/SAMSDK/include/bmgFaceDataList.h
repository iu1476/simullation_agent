#ifndef bmgFaceDataList_h
#define bmgFaceDataList_h

// Begin local Includes

#include <omiBlockedArrayUint.h>
#include <bmeTypes.h>
#include <g3dVector.h>
#include <bmeFEMList.h>

// forward declarations
class bmeFEMFaceList;

struct bmgFaceData
{
    g3dVector faceNormal;
    bmeFace bmeFace;
};

class bmgFaceDataList : public omiBlockedArrayUint 
{
public:

    bmgFaceDataList() :
        omiBlockedArrayUint(128, 10), numFaces(0), faceData(0)
    {}

    ~bmgFaceDataList();

    void Initialize(const bmeFEMFaceList* flist);

    const bmgFaceData* GetFaceData(uint elem_index, uint face_index) const;

    inline bmeFace GetFace(uint elem_index, uint face_index) const;

    inline bmeFace GetFace(uint index) const
    {
        return GetFace(BMEFCINDEXTOELEM(index), BMEFCINDEXTOFACE(index));
    }

    inline const g3dVector* GetFaceNormal(uint elem_index,
        uint face_index) const;

    inline const g3dVector* GetFaceNormal(uint index) const
    {
        return GetFaceNormal(BMEFCINDEXTOELEM(index),
            BMEFCINDEXTOFACE(index));
    }

    uint NumFaces() const { return numFaces; }

    inline const bmgFaceData* operator [] (uint index) const
    {
        return faceData + index + 1;
    }

    int MappedIndex(uint elemIndex, uint faceIndex) const;

private:
    uint       numFaces; // 40, 10
    bmgFaceData* faceData; // 48, 6

    bmgFaceDataList(const bmgFaceDataList& nlist) :
        omiBlockedArrayUint(nlist), numFaces(0), faceData(0)
    {}
};

inline bmeFace bmgFaceDataList::GetFace(uint elem_index,
    uint face_index) const
{
    const bmgFaceData* fdata = GetFaceData(elem_index, face_index);

    return fdata ? fdata->bmeFace : faceData->bmeFace;
}

inline const g3dVector* bmgFaceDataList::GetFaceNormal(uint elem_index,
    uint face_index) const
{
    const bmgFaceData* fdata = GetFaceData(elem_index, face_index);
    return fdata ? &fdata->faceNormal : 0;
}


#endif
