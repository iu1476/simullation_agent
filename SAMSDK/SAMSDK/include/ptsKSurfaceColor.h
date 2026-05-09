/* -*- mode: c++ -*- */
#ifndef ptsKSurfaceColor_h
#define ptsKSurfaceColor_h

// Begin local includes
#include <cowListString.h>
#include <omuAtom.h>
#include <smgAttributeColor.h>

//
// Class definition
//

class ptsKSurfaceColor : public smgAttributeColor
{

public:

    // Constructor, Destructor
    ptsKSurfaceColor();
    virtual ~ptsKSurfaceColor();

    const omuAtom& Type() const;
    void GetNames(void* scene, cowListString&);
    void ProcessName(void* vscene, int colorId, const QString& name);

protected:
    cowListString intSurfNames; // 8

private:
    //Type information
    omuAtom typeAtom; // 40
    cowListString surfNames; // 48

};

#endif  // #ifdef ptsKSurfaceColor_h