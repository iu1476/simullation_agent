/* -*- mode: c++ -*- */
#ifndef gruGlobeSymbol_h
#define gruGlobeSymbol_h

// Includes

// Begin local includes
#include <gruSymbol.h>
#include <gruTextGlyph.h>
#include <gruSphereGlyph.h>

// Forward declarations
class gdrRenderer;
class QString;

// Class definitions
class gruGlobeSymbol : public gruSymbol
{
public:
    gruGlobeSymbol(const g3dPoint&, const g3dPoint&,
        const QString&, const float, const g3dColor&,
        const g3dVector& x1 = g3dVector(),
        const g3dVector& y1 = g3dVector(),
        const g3dVector& z1 = g3dVector(),
        const bool shwAxes = false, float triadScaling = 1.0);
    ~gruGlobeSymbol();

    virtual gruSymbol* Copy() const;

    // Draw methods:
    void DrawWire(gdrRenderer&, bool viewDynamics)    const;
    virtual void SetPrimaryColor(const g3dColor& c);

    void SetDepthTest(bool flag) {
        depthTest = flag;
        text.SetDepthTest(flag);
    }

private:

    // Customization methods:
    void SetType(const g3dColor& color);
    g3dVector X1, Y1, Z1;
    gruSphereGlyph sphere;
    gruTextGlyph   text;
    bool	    showText;
    bool	    showAxes;
    bool            depthTest;
    float	    triadSize;

    // These are used to hold the area of the symbol.
    g3dPoint	    center;
    float	    radius;
};

#endif