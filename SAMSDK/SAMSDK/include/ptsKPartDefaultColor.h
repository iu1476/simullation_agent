/* -*- mode: c++ -*- */
#ifndef ptsKPartDefaultColor_h
#define ptsKPartDefaultColor_h

// Begin local includes
#include <cowListString.h>
#include <omuAtom.h>
#include <smgAttributeColor.h>

//
// Class definition
//

class ptsKPartDefaultColor : public smgAttributeColor
{

public:
    // Constructor, Destructor
    ptsKPartDefaultColor();
    virtual ~ptsKPartDefaultColor();

    const omuAtom& Type() const;
    void GetNames(void* scene, cowListString&);
    void ProcessName(void* vscene, int colorId, const QString& name);
protected:


private:
    //Type information
    omuAtom _typeAtom; // 8

};

#endif  // #ifdef ptsKPartDefaultColor_h