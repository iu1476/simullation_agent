/* -*- mode: c++ -*- */
#ifndef kcoKConstraintSymbolColor_h
#define kcoKConstraintSymbolColor_h

// Includes

// begin local includes
#include <omiSingleton.h>
#include <g3dColor.h>

class kcoKConstraintSymbolColor : public omiSingleton<kcoKConstraintSymbolColor>
{
    friend class omiSingleton<kcoKConstraintSymbolColor>;

public:

    ~kcoKConstraintSymbolColor();

    const g3dColor& HighlightColor() const { return highlightColor; }
    const g3dColor& DefaultColor(bool hilite) const;
    const g3dColor& SpiderWebColor(bool hilite) const;
    const g3dColor& CouplingColor(bool hilite) const;
    const g3dColor& MPCColor(bool hilite) const;
    const g3dColor& MPCWebColor(bool hilite) const;

private:

    kcoKConstraintSymbolColor();

    g3dColor highlightColor; // 0, 0; 4, 1; 8, 2; 12, 3
    g3dColor defaultColor; // 16, 4; 20, 5; 24, 6; 28, 7
    g3dColor spiderWebColor; // 32, 8; 36, 9; 40, 10, 44, 11
    g3dColor couplingColor; // 48, 12; 52, 13; 56, 14; 60, 15
    g3dColor mpcColor; // 64, 16
    g3dColor mpcWebColor; // 80, 20
};

#endif