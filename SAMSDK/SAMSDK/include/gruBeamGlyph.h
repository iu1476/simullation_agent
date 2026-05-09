/* -*- mode: c++ -*- */
#ifndef gruBeamGlyph_h
#define gruBeamGlyph_h

//
// Includes
//

// Begin local includes
#include <g3dColor.h>
#include <g3dPoint.h>
#include <g3dVector.h>
#include <g3dUtils.h>

//
// Forward declarations
//

class gdrRenderer;
class gruProfileData;
class omiBlkBitVect;

//
// Class definition
//

class gruBeamGlyph
{
public:

    gruBeamGlyph();

    ~gruBeamGlyph();

    virtual gruBeamGlyph* Copy() const;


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
    g3dColor primaryColor;
    int m_vertexArraySize;
    int m_scalarArraySize;
    float* m_vertexArray;
    float* m_nvertexArray;
    float* m_scalarArray;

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
        float value1 = 0.0,
        float value2 = 0.0)const;

    gruBeamGlyph(const gruBeamGlyph& copy);

};

#endif  // #ifdef gruBeamGlyph_h