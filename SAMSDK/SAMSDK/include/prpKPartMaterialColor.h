/* -*- mode: c++ -*- */
#ifndef prpKPartMaterialColor_h
#define prpKPartMaterialColor_h

// Begin local includes
#include <cowListString.h>
#include <omuAtom.h>
#include <smgAttributeColor.h>
#include <gdyCompositeHitSetMap.h>

//
// Class definition
//

class prpKPartMaterialColor : public smgAttributeColor
{

public:

    // Constructor, Destructor
    prpKPartMaterialColor();
    virtual ~prpKPartMaterialColor();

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

#endif  // #ifdef prpKPartMaterialColor_h