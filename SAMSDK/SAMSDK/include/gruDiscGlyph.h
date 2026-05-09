/* -*- mode: c++ -*- */
// Based on gruArrowGlyph
#ifndef gruDiscGlyph_h
#define gruDiscGlyph_h

//
// Includes
//

// begin local includes

#include <gruDisc.h>

//
// Class definition
//


class gruDiscGlyph : public gruDisc
{
public:
    gruDiscGlyph(bool bTreatLengthAsMM = false);
    gruDiscGlyph(const g3dRay&, bool bTreatLengthAsMM = false);
    gruDiscGlyph(const g3dPoint&, const g3dVector&, float coneR, float crossRadiusPercent = 1.0f, bool bTreatLengthAsMM = false);
    gruDiscGlyph(const g3dListPoint&, const g3dListVector&, float coneR, float crossRadiusPercent = 1.0f, bool bTreatLengthAsMM = false);
    ~gruDiscGlyph();

    virtual gruDisc* Copy() const;


    /////////////////////////
    // DiscGlyph Customization methods
    void SetPrimaryColor(const g3dColor& c) { SetColor(c); }

    // if true then depth test will be used at all times
    void UseDepthTest(bool b) { m_bUseDepthTest = b; }

    /////////////////////////
    // Draw methods
    virtual void DrawWire(gdrRenderer&, bool viewDynamics = false) const;
    void DrawWireCommon(gdrRenderer& r, float len) const
    {
        DrawCommon(r, m_positions, m_directions, false);
    }
    void DrawFillCommon(gdrRenderer& r, float len) const
    {
        DrawCommon(r, m_positions, m_directions, false);
    }

private:
    // if true then depth test will be used at all times
    bool               m_bUseDepthTest;
};

#endif  // #ifdef gruDiscGlyph_h