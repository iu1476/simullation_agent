#ifndef gruFieldSymbol_h
#define gruFieldSymbol_h

// begin local includes
#include <gruSymbol.h>
#include <gruArrowGlyph.h>

class gdrRenderer;

class gruFieldSymbol : public gruSymbol
{
public:
    enum fieldShapeEnm { ARROW, ARROW_TWO_HEADS, CIRCLE, SQUARE, TRIA, DIAMOND };

    // FieldSymbols are Yellow by default.
    gruFieldSymbol(const g3dPoint&, const g3dVector&, fieldShapeEnm shape,
        const g3dColor& color, bool flipArrow = false);

    gruFieldSymbol(const g3dPoint&, float len, fieldShapeEnm shape,
        const g3dColor& color);

    gruFieldSymbol(const g3dListPoint&, const g3dListVector&, fieldShapeEnm shape,
        const g3dColor& color, bool flipArrow = false, bool thinBunched = true);

    gruFieldSymbol(const g3dListPoint&, float len, fieldShapeEnm shape,
        const g3dColor& color);

    ~gruFieldSymbol();

    virtual gruSymbol* Copy() const;

    /////////////////////////
    // Draw methods:
    void DrawWire(gdrRenderer&, bool viewDynamics) const;

    /////////////////////////
    // FieldSymbol Customization methods:
    int GetType() { return (int)fieldShape; }

    virtual void SetPrimaryColor(const g3dColor& c);

    void SetThinBunched(bool in);

private:
    void SetType(bool flipArrow = false);

    fieldShapeEnm   fieldShape;
    gruArrowGlyph  primaryArrow;
    float dimension;
    bool m_thinBunched;
};

#endif  // #ifdef gruFieldSymbol_h