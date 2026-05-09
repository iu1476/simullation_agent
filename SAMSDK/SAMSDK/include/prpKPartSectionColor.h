/* -*- mode: c++ -*- */
#ifndef prpKPartSectionColor_h
#define prpKPartSectionColor_h

// Begin local includes
#include <cowListString.h>
#include <omuAtom.h>
#include <smgAttributeColor.h>
#include <gdyCompositeHitSetMap.h>

class prpKPartSectionColor : public smgAttributeColor
{
public:
    // Constructor, Destructor
    prpKPartSectionColor();
    virtual ~prpKPartSectionColor();

    const omuAtom& Type() const;
    void GetNames(void* scene, cowListString&);
    void InitData(void* vscene);
    void ProcessName(void* vscene, int colorId, const QString& name);

protected:
    gdyCompositeHitSetMap compositeHitSetMap; // 8

private:
    //Type information
    omuAtom _typeAtom; // 32
};

#endif  // #ifdef prpKPartSectionColor_h