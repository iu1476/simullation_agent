/* -*- mode: c++ -*- */
#ifndef gruFastenerSymbol_h
#define gruFastenerSymbol_h

//
// Includes
//

// begin local includes

#include <gruSymbol.h>
#include <gruDiscGlyph.h>



//
// Forward declarations
//

class gdrRenderer;


//
// Class definitions
//

class gruFastenerSymbol : public gruSymbol
{
public:

    gruFastenerSymbol(const g3dPoint&,
        const g3dVector&,
        const g3dColor& color,
        float r,
        float crossRadiusPercent = 1.0f);

    gruFastenerSymbol(const g3dListPoint&,
        const g3dListVector&,
        const g3dColor& color,
        float r,
        float crossRadiusPercent = 1.0f);

    ~gruFastenerSymbol();

    virtual gruSymbol* Copy() const;

    /////////////////////////
    // Draw methods: 
    void DrawWire(gdrRenderer&, bool viewDynamics) const;
    virtual void SetPrimaryColor(const g3dColor& c);
private:

    gruDiscGlyph   primaryDisc;
};

#endif  // #ifdef gruFastenerSymbol_h