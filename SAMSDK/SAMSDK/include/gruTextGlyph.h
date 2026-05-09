/* -*- mode: c++ -*- */
#ifndef gruTextGlyph_h
#define gruTextGlyph_h
/* -*- mode: c++ -*- */

//
// Includes
//

// begin local includes

#include <QString>
#include <g3dColor.h>
#include <g3dPoint.h>
#include <gdrTypes.h>


//
// Forward declarations
//

class gdrRenderer;
class fspFontServer;

//
// Class definition
//

class gruTextGlyph
{
public:

    gruTextGlyph();
    gruTextGlyph(const QString&, const g3dPoint&);
    ~gruTextGlyph();

    virtual gruTextGlyph* Copy() const;

    /////////////////////////
    // Draw methods
    virtual void DrawWire(gdrRenderer&, bool viewDynamics) const;
    void DrawStdWire(gdrRenderer&, bool viewDynamics) const;

    virtual void DrawFill(gdrRenderer&, bool viewDynamics) const;
    void DrawStdFill(gdrRenderer&, bool viewDynamics) const;

    // TextGlyph Customization methods
    void SetPrimaryColor(const g3dColor& c) { primaryColor = c; }
    void SetFont(const QString& fontString) { font = fontString; }
    void SetDepthTest(bool val) { depthTest = val; }
    void SetPositionEnum(gdrPositionEnum posEnum) { positionEnum = posEnum; }

    /////////////////////////
    // Symbol Retrieval methods: 
    const g3dPoint& GetPosition() const { return position; }
    const g3dColor& GetPrimaryColor() const { return primaryColor; }
    const QString& GetText() const { return text; }
    gdrPositionEnum GetPositionEnum() const { return positionEnum; }

private:

    QString text; // 8, 1; 16, 2
    g3dPoint position; // 24, 6; 28, 7; 32, 8; 36, 9 
    g3dColor primaryColor; // 40, 10; 44, 11; 48, 12; 52, 13
    QString font; // 56, 7; 64, 8
    gdrPositionEnum positionEnum; // 72, 18 
    bool depthTest; // 76
};

#endif  // #ifdef gruTextGlyph_h