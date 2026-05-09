#ifndef prpKAssemblySectionColor_h
#define prpKAssemblySectionColor_h

// Begin local includes
#include <cowListString.h>
#include <omuAtom.h>
#include <smgAttributeColor.h>
#include <gdyCompositeHitSetMap.h>

//
// Class definition
//

class prpKAssemblySectionColor : public smgAttributeColor
{

public:

    // Constructor, Destructor
    prpKAssemblySectionColor();
    virtual ~prpKAssemblySectionColor();

    const omuAtom& Type() const;
    void GetNames(void* scene, cowListString&);
    void InitData(void* vscene);
    void ProcessName(void* vscene, int colorId, const QString& name);

protected:

    gdyCompositeHitSetMap compositeHitSetMap;

private:
    //Type information
    omuAtom _typeAtom;

};

#endif  // #ifdef prpKAssemblySectionColor_h