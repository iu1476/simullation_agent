#ifndef bmeFEMFaceListTrav_h
#define bmeFEMFaceListTrav_h


// Begin local Includes

#include <bmeFEMElComListTrav.h>
#include <bmeFEMFaceList.h>
/*todo
#include <pnt_debugPrint.h>
*/

class bmeFEMFaceListTrav : public bmeFEMElComListTrav {
public:
    bmeFEMFaceListTrav(const bmeFEMFaceList* reflist) :
        bmeFEMElComListTrav(reflist, 3) {}
    bmeFEMFaceListTrav(const bmeFEMFaceListTrav& trav) :
        bmeFEMElComListTrav(trav) {}

    ~bmeFEMFaceListTrav();

    inline bool FirstFace(ElementFaceEdge& elem_face) {
        uint index;
        bool flag = First(index);
        elem_face.elemIndex = index >> 3;
        elem_face.elemFace = index & 7;
        return flag;
    }

    inline bool FirstFace(ElementFaceEdge& elem_face,
        uint& elm_class_idx,
        const bmeElementClass*& cls) {
        Initbme_FEMElComList();
        bool flag = FirstFace(elem_face);
        if (flag) cls = GetClassAndIndex(elem_face.elemIndex,
            elm_class_idx);
        return flag;
    }

    inline bool NextFace(ElementFaceEdge& elem_face) {
        uint index = 0;
        bool flag = Next(index);
        elem_face.elemIndex = index >> 3;
        elem_face.elemFace = index & 7;
        return flag;
    }

    inline bool NextFace(ElementFaceEdge& elem_face,
        uint& elm_class_idx,
        const bmeElementClass*& cls) {
        bool flag = NextFace(elem_face);
        if (flag) cls = GetClassAndIndex(elem_face.elemIndex,
            elm_class_idx);
        return flag;
    }

    inline bool NextClassFace(ElementFaceEdge& elem_face,
        uint& elm_class_idx,
        const bmeElementClass*& cls) {
        uint index;
        bool flag = NextClass(index, elm_class_idx, cls);
        if (flag) {
            elem_face.elemIndex = index >> 3;
            elem_face.elemFace = index & 7;
        }
        return flag;
    }

    bool FirstFaceMask(uint& elem_index, uchar& face_mask);

    inline bool FirstFaceMask(uint& elem_index, uint& elmclsidx,
        const bmeElementClass*& cls,
        uchar& face_mask) {
        Initbme_FEMElComList();
        bool flag = FirstFaceMask(elem_index, face_mask);
        if (flag) cls = GetClassAndIndex(elem_index, elmclsidx);
        return flag;
    }

    bool NextFaceMask(uint& elem_index, uchar& face_mask);

    inline bool  NextFaceMask(uint& elem_index, uint& elmclsidx,
        const bmeElementClass*& cls,
        uchar& face_mask) {
        bool flag = NextFaceMask(elem_index, face_mask);
        if (flag) cls = GetClassAndIndex(elem_index, elmclsidx);
        return flag;
    }

    bool FirstByFace(ElementFaceEdge& elem_face,
        const bmeElementClass* cls,
        bool& have_next);
    bool NextByFace(ElementFaceEdge& elem_face);

    bool FirstByEdge(ElementFaceEdge& elem_edge,
        const bmeElementClass* cls,
        bool& have_next);
    bool NextByEdge(ElementFaceEdge& elem_edge);

    inline bool GetFace(ElementFaceEdge elem_face) const {
        return GetBit((elem_face.elemIndex << 3) + elem_face.elemFace);
    }

    inline bool CurrentFace(ElementFaceEdge& elem_face,
        uint& elmclsidx,
        const bmeElementClass*& cls)
    {
        elem_face.elemIndex = currentIndex >> 3;
        elem_face.elemFace = currentIndex & 7;
        elmclsidx = elem_face.elemIndex - classOffset;
        cls = currentClass;
        return More();
    }
};

#endif