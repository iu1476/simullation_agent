/* -*- mode: c++ -*- */
#ifndef gruLoadSymbol_h
#define gruLoadSymbol_h
//
// Includes
//

// begin local includes

#include <gruSymbol.h>
#include <gruArrowGlyph.h>
#include <gruSphereGlyph.h>



//
// Forward declarations
//

class gdrRenderer;


//
// Class definitions
//

class gruLoadSymbol : public gruSymbol
{
public:

    enum loadShapeEnm { ARROW, ARROW_TWO_HEADS, ARROW_THREE_HEADS, SPHERE, CIRCLE, SQUARE };

    // LoadSymbols are Yellow by default. 

    gruLoadSymbol(const g3dPoint&,
        const g3dVector&,
        loadShapeEnm shape,
        const g3dColor& color,
        bool flipArrow = false);

    gruLoadSymbol(const g3dPoint&,
        float len,
        loadShapeEnm shape,
        const g3dColor& color);

    gruLoadSymbol(const g3dListPoint&,
        const g3dListVector&,
        loadShapeEnm shape,
        const g3dColor& color,
        bool flipArrow = false,
        bool thin = true);

    gruLoadSymbol(const g3dListPoint&,
        float len,
        loadShapeEnm shape,
        const g3dColor& color);

    ~gruLoadSymbol();

    virtual gruSymbol* Copy() const;

    /////////////////////////
    // Draw methods: 
    void DrawWire(gdrRenderer&, bool viewDynamics) const;
    virtual void SetPrimaryColor(const g3dColor& c);

    void SetThinBunched(bool in);
private:

    loadShapeEnm loadShape; // 56, 14
    gruArrowGlyph  primaryArrow; // 64, 
    gruSphereGlyph sphere; // 216
    float dimension; // 384, 96
    bool m_thinBunched; // 388
};

#endif  // #ifdef gruLoadSymbol_h