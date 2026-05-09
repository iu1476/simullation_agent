/* -*- mode: c++ -*- */
#ifndef bmgBeamGlyph_h
#define bmgBeamGlyph_h

//
// Includes
//

// Begin local includes
#include <g3dColor.h>
#include <g3dPoint.h>
#include <g3dVector.h>
#include <g3dUtils.h>

#include <bmgBaseGObj.h>

//
// Forward declarations
//

class gdrRenderer;
class gruProfileData;
class omiBlkBitVect;
class bmgContourColor;

//
// Class definition
//

class bmgBeamGlyph : public bmgBaseGObj
{
public:

    bmgBeamGlyph();

    ~bmgBeamGlyph();

    virtual bmgBeamGlyph* Copy() const;


    // BeamGlyph Customization methods
    void SetPrimaryColor(const g3dColor& c) { primaryColor = c; }

    // New interface methods
    void DrawWire(gdrRenderer& renderer,
        uint entityId,
        g3dPoint& start,
        g3dPoint& end,
        const g3dVector& n1,
        const g3dVector& n2,
        const gruProfileData* profile,
        const g3dColor& color,
        bool hilite,
        float translucency = 1.0)const;
    void DrawFill(gdrRenderer& renderer,
        uint entityId,
        g3dPoint& start,
        g3dPoint& end,
        const g3dVector& n1,
        const g3dVector& n2,
        const gruProfileData* profile,
        const g3dColor& color,
        bool hilite,
        float translucency = 1.0,
        bool hidden = false)const;
    void DrawContour(gdrRenderer& renderer,
        uint entityId,
        g3dPoint& start,
        g3dPoint& end,
        const g3dVector& n1,
        const g3dVector& n2,
        const gruProfileData* profile,
        float value1, float value2,
        bool hilite,
        float translucency = 1.0,
        bool hidden = false)const;

private:

    g3dPrimitiveEnum g3dCapFacetType;
    g3dColor primaryColor; // 8, 2
    int m_vertexArraySize; // 24, 6
    int m_scalarArraySize; // 28, 7
    float* m_vertexArray; // 32, 4
    float* m_nvertexArray; // 40, 5
    float* m_scalarArray; // 48, 6

    void SetVertexArraySize(int siz);
    void SetScalarArraySize(int siz);

    // new interface

    void DrawEdges(gdrRenderer& renderer,
        g3dPoint& start,
        g3dPoint& end,
        const g3dVector& n1,
        const g3dVector& n2,
        const gruProfileData* profile,
        const g3dColor& color,
        float translucency,
        bool hilite,
        bool wireframe)const;
    void DrawFacets(gdrRenderer& renderer,
        g3dPoint& start,
        g3dPoint& end,
        const g3dVector& n1,
        const g3dVector& n2,
        const gruProfileData* profile,
        bool wireframe,
        bool isContour = false,
        float* values1 = 0,
        float* values2 = 0,
        bool = false,
        int = 1,
        bool = false,
        const bmgContourColor* = 0
    ) const;

    bmgBeamGlyph(const bmgBeamGlyph& copy);

};

#endif  // #ifdef bmgBeamGlyph_h