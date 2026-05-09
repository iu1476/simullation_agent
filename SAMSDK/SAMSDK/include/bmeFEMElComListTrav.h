#ifndef bmeELEMBASEDLISTTRAV_H
#define bmeELEMBASEDLISTTRAV_H

class bmeElementClass;

// Begin local Includes

#include <bmeFEMListTrav.h>

class bmeFEMElComListTrav : public bmeFEMListTrav
{
protected:
    uint tmpListCount; // 104, 26
    uint tmpListIndex; // 108, 27
    uint tmpListSize; // 112, 28

    union 
    {
        ElementNode* currentENode;
        ElementFaceEdge* currentEface;
    }; // 120, 15

    union 
    {
        ElementNode* enodeHolder;
        ElementFaceEdge* efaceHolder;
    };// 128, 16
    const bmeElementClass** eclassHolder; // 136, 17
    const bmeElementClass* currentClass; // 144, 18
    uint elemOrder; // 152, 38
    uint classIndex; // 156, 39
    uint classOffset; // 160, 40 
    uint classMax; // 164, 41

    bool NextClass(uint& bitidx, uint& elmclsidx, const bmeElementClass*& cls);

    bmeFEMElComListTrav(const bmeFEMList* reflist, uint elem_order);
    bmeFEMElComListTrav(const bmeFEMElComListTrav& trav);
    bmeFEMElComListTrav& operator=(const bmeFEMElComListTrav& trav);

public:


    virtual ~bmeFEMElComListTrav();

    void Initbme_FEMElComList();

    const bmeElementClass* GetClassAndIndex(uint elmidx, uint& elmclsidx);

    uint CurrentClassIndex() const 
    {
        return classIndex;
    }
};

#endif