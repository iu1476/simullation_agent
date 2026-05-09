/* -*- mode: c++ -*- */
#ifndef smgCut_H
#define smgCut_H

//
// SECTION: System includes
//

//
// Begin local includes
#include <sesCEnums.h>

//
// SECTION: Forward declarations
//
class g3dPoint;
class g3dVector;
//
// SECTION: Class definition
//


class smgCut
{
public:

    smgCut();
    smgCut(sesCCutTypeEnm type);
    smgCut(const smgCut* cut);

    virtual ~smgCut();
    virtual smgCut* Copy() const = 0;
    virtual bool operator ==(const smgCut&);
    sesCCutTypeEnm CutType() const { return cutType; }

    float Position() const { return position; }
    void SetPosition(float val) { position = val; }

    bool DrawAbove() const { return drawAbove; }
    void SetDrawAbove(bool val) { drawAbove = val; }
    bool DrawCap() const { return drawCap; }
    void SetDrawCap(bool val) { drawCap = val; }
    bool DrawBelow() const { return drawBelow; }
    void SetDrawBelow(bool val) { drawBelow = val; }

protected:
    sesCCutTypeEnm cutType; // 8, 2
    float position; // 12, 3
    bool drawAbove; // 16
    bool drawBelow; // 17
    bool drawCap; // 18
};

#endif  // #ifndef smgCut_H