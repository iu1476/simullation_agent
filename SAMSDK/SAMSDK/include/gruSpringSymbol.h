/* -*- mode: c++ -*- */
#ifndef gruSpringSymbol_h
#define gruSpringSymbol_h

// Includes

// begin local includes
#include <gruSymbol.h>
#include <gruTextGlyph.h>
#include <gruSphereGlyph.h>

// Forward declarations
class gdrRenderer;
class QString;

// Class definitions
class gruSpringSymbol : public gruSymbol
{
public:
    gruSpringSymbol(
        const g3dPoint& pos, 
        const g3dVector& x1, 
        const g3dVector& y1,
        const g3dVector& z1, 
        const g3dPoint& pos1, 
        const g3dVector& x2,
        const g3dVector& y2, 
        const g3dVector& z2, 
        const g3dPoint& pos2,
        const QString& tStr,
        const float size, 
        const g3dColor& connColor,
        const bool highlight,
        const bool display1,
        const bool display2,
        const bool showAxes,
        float triadScaling = 1.0f
    );
    ~gruSpringSymbol();

    virtual gruSymbol* Copy() const;

    /////////////////////////
    // Draw methods:
    void DrawWire(gdrRenderer&, bool viewDynamics) const;
    virtual void SetPrimaryColor(const g3dColor& c);

    void SetDepthTest(bool flag)
    {
        depthTest = flag;
        text.SetDepthTest(flag);
    }

private:
    /////////////////////////

    g3dVector X1; // 56, 14
    g3dVector Y1; // 68, 17
    g3dVector Z1; // 80, 20
    g3dVector X2; // 92, 23
    g3dVector Y2; // 104, 26
    g3dVector Z2; // 116, 29
    gruSphereGlyph spheres; // 128, 16
    gruTextGlyph text; // 296, 37
    g3dPoint position2;  // 376, 94
    bool showArrow; // 392
    bool showText; // 393
    bool showSpheres; // 394
    bool showConnAxes1; // 395
    bool showConnAxes2; // 396
    bool depthTest; // 397
    float triadSize; // 400, 100

    // These are used to hold the area of the connector symbol.
    g3dPoint center; // 404, 101
    float radius; // 420, 105
};

#endif  // #ifdef gruSpringSymbol_h