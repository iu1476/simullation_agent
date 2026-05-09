#ifndef bmeFEMELEMLISTTRAV_H
#define bmeFEMELEMLISTTRAV_H


// Begin local Includes

#include <bmeFEMElComListTrav.h>
#include <bmeFEMElemList.h>

class bmeFEMElemListTrav : public bmeFEMElComListTrav
{
public:
    bmeFEMElemListTrav(const bmeFEMElemList* reflist) :
        bmeFEMElComListTrav(reflist, 0) {}
    bmeFEMElemListTrav(const bmeFEMElemListTrav& trav) :
        bmeFEMElComListTrav(trav) {}

    ~bmeFEMElemListTrav();

    inline bool FirstElem(uint& elem_idx, uint& elem_class_idx, const bmeElementClass*& cls)
    {
        Initbme_FEMElComList();
        bool flag = First(elem_idx);
        if (flag) cls = GetClassAndIndex(elem_idx, elem_class_idx);
        return flag;
    }

    inline bool NextElem(uint& elem_idx, uint& elem_class_idx, const bmeElementClass*& cls)
    {
        bool flag = Next(elem_idx);
        if (flag) cls = GetClassAndIndex(elem_idx, elem_class_idx);
        return flag;
    }

    inline bool NextClassElem(uint& elem_idx, uint& elem_class_idx,
        const bmeElementClass*& cls) 
    {
        return NextClass(elem_idx, elem_class_idx, cls);
    }

    bool FirstByNode(uint node_index, ElementNode& elem_node);
    bool NextByNode(ElementNode& elem_node);

    bool FirstByFace(ElementFaceEdge& elem_face, const bmeElementClass* cls, bool& have_next);
    bool NextByFace(ElementFaceEdge& elem_face);

    bool IsWireElement();

    bool IsShellElement();

    bool Is2DContinuumElement();
};

#endif