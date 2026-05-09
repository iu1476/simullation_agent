/* -*- mode: c++ -*- */
#ifndef gruConnectorSymbol_h
#define gruConnectorSymbol_h

// Includes

// begin local includes
#include <gruSymbol.h>
#include <gruTextGlyph.h>
#include <gruSquareSymbol.h>
#include <gruTriangleSymbol.h>

// Forward declarations
class gdrRenderer;
class QString;

// Class definitions
class gruConnectorSymbol : public gruSymbol
{
public:
    gruConnectorSymbol(const g3dPoint&, const g3dVector&, const g3dVector&,
        const g3dVector&, const g3dPoint&, const g3dVector&,
        const g3dVector&, const g3dVector&, const g3dPoint&,
        const QString&, float, const g3dColor&,
        bool, bool, bool, bool, bool, bool,
        float triadScaling = 1.0, int csys1Type = 1, int csys2Type = 1);
    ~gruConnectorSymbol();

    virtual gruSymbol* Copy() const;

    // Draw methods:
    void DrawWire(gdrRenderer&, bool viewDynamics)    const;
    virtual void SetPrimaryColor(const g3dColor& c);

    void SetDepthTest(bool flag) {
        depthTest = flag;
        text.SetDepthTest(flag);
    }
    virtual void SetHighlight(bool hlight);
    void SetUseDefaultColor(bool useDefault)
    {
        useDefaultColor = useDefault;
    }
    void SetShowArrow(bool val) { showArrow = val; }

private:

    // ConnectorSymbol Customization methods:
    void SetType(const g3dColor& color);
    g3dVector X1, Y1, Z1, X2, Y2, Z2;
    gruSquareSymbol	blob1;
    gruTriangleSymbol	blob2;
    gruTextGlyph	text;
    g3dPoint	    position2;
    bool	    showArrow, showText;
    bool	    showSpheres;
    bool	    showBlob1, showBlob2;
    bool	    showConnAxes1, showConnAxes2;
    int             csys1Flag, csys2Flag;
    bool            depthTest;
    float	    triadSize;

    // These are used to hold the area of the connector symbol.
    g3dPoint	    center;
    float	    radius;
    bool	    highlight;
    bool            useDefaultColor;
};

#endif  // #ifdef gruConnectorSymbol_h