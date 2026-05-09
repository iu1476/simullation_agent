/* -*- mode: c++ -*- */
#ifndef ptsKPartColor_h
#define ptsKPartColor_h

// Begin local includes
#include <cowListString.h>
#include <omuAtom.h>
#include <smgAttributeColor.h>

//
// Class definition
//

class ptsKPartColor : public smgAttributeColor
{

public:

    // Constructor, Destructor
    ptsKPartColor();
    virtual ~ptsKPartColor();

    const omuAtom& Type() const;
    void GetNames(void* scene, cowListString&);
    void ProcessName(void* vscene, int colorId, const QString& name);

protected:

private:
    //Type information
    omuAtom _typeAtom; // 8

};

#endif  // #ifdef ptsKPartColor_h