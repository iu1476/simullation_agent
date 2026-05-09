/* -*- mode: c++ -*- */
#ifndef ptsKSetColor_h
#define ptsKSetColor_h

// Begin local includes
#include <cowListString.h>
#include <omuAtom.h>
#include <smgAttributeColor.h>

//
// Class definition
//

class ptsKSetColor : public smgAttributeColor
{

public:

    // Constructor, Destructor
    ptsKSetColor();
    virtual ~ptsKSetColor();

    const omuAtom& Type() const;
    void GetNames(void* scene, cowListString&);
    void ProcessName(void* vscene, int colorId, const QString& name);

protected:
    cowListString _intSetNames; // 8

private:
    //Type information
    omuAtom _typeAtom; // 40
    cowListString _setNames; // 48

};

#endif  // #ifdef ptsKSetColor_h