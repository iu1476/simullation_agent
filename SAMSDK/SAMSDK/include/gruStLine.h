/* -*- mode: c++ -*- */
#ifndef gruStLine_h
#define gruStLine_h

#ifdef InterfacePragma
#pragma interface
#endif
//
// Includes
//

// begin local includes

#include <g3dPoint.h>
#include <g3dVector.h>
#include <g3dRay.h>
#include <g3dColor.h>

//
// Forward declarations
//

class gdrRenderer;

//
// Class definition
//


class gruStLine
{
public:

    gruStLine();
    gruStLine(const g3dPoint&, const g3dVector&);
    gruStLine(const g3dPoint&, const g3dPoint&);
    gruStLine(const g3dListPoint&);// bunch of start and end points

    ~gruStLine() {}
    virtual gruStLine* Copy() const;


    /////////////////////////
    // Draw methods
    virtual void DrawWire(gdrRenderer&, bool use_renderer_settings = false) const;


    // Line Customization methods
    void AddPoints(const g3dPoint&, const g3dPoint&);
    void SetColor(const g3dColor& c) { primaryColor = c; }
    void SetLineStyle(g3dLineStyleEnum style) { lineStyle = style; }
    void SetLineThickness(g3dLineThicknessEnum  thick) { lineThickness = thick; }

    // When lines are very tiny in the viewport, a marker can be used to 
    // insure the lines are visible.
    void SetMarkTiny(bool tf) { _markTiny = tf; }
    bool MarkTiny() const { return _markTiny; }

    /////////////////////////////////
    // Retrieval Methods
    const g3dListPoint& GetPositions() const { return positions; }
    g3dColor   GetColor() const { return primaryColor; }
    g3dLineStyleEnum GetLineStyle() const { return lineStyle; }
    g3dLineThicknessEnum GetLineThickness() const { return lineThickness; }



protected:

    g3dListPoint  positions; // 8

    g3dColor primaryColor; // 40
    g3dLineStyleEnum lineStyle; // 56, 14
    g3dLineThicknessEnum lineThickness; // 60, 15

    bool _markTiny; // 64
};
#endif  // #ifdef gruStLine_h