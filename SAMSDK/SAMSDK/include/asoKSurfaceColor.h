/* -*- mode: c++ -*- */
#ifndef asoKSurfaceColor_h
#define asoKSurfaceColor_h

// Begin local includes
#include <cowListString.h>
#include <omuAtom.h>
#include <smgAttributeColor.h>

//
// Class definition
//

class asoKSurfaceColor : public smgAttributeColor
{

public:

    // Constructor, Destructor
    asoKSurfaceColor();
    virtual ~asoKSurfaceColor();

    const omuAtom& Type() const;
    void GetNames(void* scene, cowListString&);
    void ProcessName(void* vscene, int colorId, const QString& name);

protected:
    cowListString intInstSurfNames; // 8
    cowListString intAssySurfNames; // 40

private:
    //Type information
    omuAtom typeAtom; // 72
    cowListString instSurfNames; // 80
    cowListString assySurfNames; // 112
};

#endif  // #ifdef asoKSurfaceColor_h