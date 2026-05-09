/* -*- mode: c++ -*- */
#ifndef gruTextSymbol_h
#define gruTextSymbol_h

// Begin local includes
#include <gruSymbol.h>
#include <gruTextGlyph.h>

class gdrRenderer;

class gruTextSymbol : public gruSymbol
{
public:
    // TextSymbols are Yellow by default.
    gruTextSymbol(
        const QString& txt, 
        const g3dPoint& position,
        const g3dColor& color
    );
    ~gruTextSymbol();

    virtual gruSymbol* Copy() const;

    // Draw methods:
    void DrawWire(gdrRenderer&, bool viewDynamics) const;
    virtual void SetPrimaryColor(const g3dColor& c);
    void SetFont(const QString& fontString) { text.SetFont(fontString); }

private:
    gruTextGlyph text;
};

#endif  // #ifdef gruTextSymbol_h