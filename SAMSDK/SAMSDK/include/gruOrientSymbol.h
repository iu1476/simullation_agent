#ifndef gruOrientSymbol_h
#define gruOrientSymbol_h

// Begin local includes
#include <QString>
#include <g3dPoint.h>
#include <g3dVector.h>
#include <g3dColor.h>
#include <gruSymbol.h>
#include <gruArrowGlyph.h>

// Forward declarations
class gdrRenderer;

class gruOrientSymbol : public gruSymbol
{
public:
    // OrientSymbols are Red by default.
    gruOrientSymbol(const g3dPoint&, const g3dVector&, const g3dColor& color,
        const QString& text = QString());
    gruOrientSymbol(const g3dListPoint&, const g3dListVector&, const g3dColor& color,
        const QString& text = QString());
    ~gruOrientSymbol();

    virtual gruSymbol* Copy() const;

    /////////////////////////
    // Draw methods:
    void DrawWire(gdrRenderer&, bool viewDynamics) const;
    virtual void SetPrimaryColor(const g3dColor& c);
    void SetFont(const QString&);

private:
    gruArrowGlyph  primaryArrow;
    float dimension;
    QString text;
    g3dListPoint textPoints;
    g3dListVector directions;
    QString font;
    g3dColor primaryColor;
    bool depthTest;
};

#endif  // #ifdef gruOrientSymbol_h