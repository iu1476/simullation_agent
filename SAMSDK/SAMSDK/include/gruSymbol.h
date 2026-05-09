/* -*- mode: c++ -*- */
#ifndef gruSymbol_h
#define gruSymbol_h

//
// Includes
//

// begin local includes

#include <g3dColor.h>
#include <g3dPoint.h>

//
// Forward declarations
//

class gdrRenderer;

//
// Class definition
//


class gruSymbol
{
public:
    gruSymbol();
    gruSymbol(const g3dPoint&);
    gruSymbol(const g3dPoint&, const g3dColor&);
    gruSymbol(const g3dListPoint&);
    gruSymbol(const g3dListPoint&, const g3dColor&);

    virtual ~gruSymbol();

    virtual gruSymbol* Copy() const = 0;

    /////////////////////////
    // Draw methods: 
    virtual void DrawWire(gdrRenderer&, bool viewDynamics)     const = 0;
    // The next three just call DrawWire (above) if not overridden.
    virtual void DrawStdWire(gdrRenderer&, bool viewDynamics)  const;
    virtual void DrawFill(gdrRenderer&, bool viewDynamics)     const;
    virtual void DrawStdFill(gdrRenderer&, bool viewDynamics)  const;

    virtual const g3dPoint& GetPosition()     const { return positions.ConstGet(0); }

    const g3dColor& GetPrimaryColor() const { return primaryColor; }
    virtual void SetPrimaryColor(const g3dColor& c) { primaryColor = c; }
    virtual void SetHighlight(bool hLight);

protected:

    // checks for visibility and draws the markers
    void DrawWireCommon(gdrRenderer&, g3dMarkerEnum, float, bool viewDynamics) const;

    g3dListPoint positions; // 8
    g3dColor     primaryColor; // 40

};

#endif  // #ifdef gruSymbol_h
