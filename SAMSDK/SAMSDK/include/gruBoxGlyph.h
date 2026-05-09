#ifndef gruBoxGlyph_h
#define gruBoxGlyph_h
/* -*- mode: c++ -*- */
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

class gruBoxGlyph
{
public:

    gruBoxGlyph();
    gruBoxGlyph(const g3dPoint&, float);
    ~gruBoxGlyph();

    virtual gruBoxGlyph* Copy() const;

    /////////////////////////
    // Draw methods
    virtual void DrawWire(gdrRenderer&) const;
    void DrawStdWire(gdrRenderer&) const;

    virtual void DrawFill(gdrRenderer&) const;
    void DrawStdFill(gdrRenderer&) const;

    // BoxGlyph Customization methods
    void SetPrimaryColor(const g3dColor& c) { primaryColor = c; }

    /////////////////////////
    // Symbol Retrieval methods: 
    const g3dPoint& GetPosition() const { return position; }
    float GetDimension() const { return dimension; }
    const g3dColor& GetPrimaryColor() const { return primaryColor; }

private:

    g3dPoint position;
    float    dimension;
    g3dColor primaryColor;

};

#endif  // #ifdef gruBoxGlyph_h