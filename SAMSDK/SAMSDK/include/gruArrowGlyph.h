/* -*- mode: c++ -*- */
#ifndef gruArrowGlyph_h
#define gruArrowGlyph_h

//
// Includes
//

// begin local includes

#include <gruArrow.h>

//
// Class definition
//


class gruArrowGlyph : public gruArrow
{
public:

    enum gruHEAD_TYPE { Single = 1, Double, Triple };

    gruArrowGlyph(bool bTreatLengthAsMM = false);
    gruArrowGlyph(const g3dRay&, bool bTreatLengthAsMM = false);
    gruArrowGlyph(const g3dPoint&, const g3dVector&, bool bTreatLengthAsMM = false);
    gruArrowGlyph(const g3dListPoint&, const g3dListVector&, bool bTreatLengthAsMM = false);
    virtual ~gruArrowGlyph();

    virtual gruArrow* Copy() const;

    gruHEAD_TYPE GetHeadType() { return m_eHeadType; }

    /////////////////////////
    // ArrowGlyph geometry
    //void SetSecondaryDirection(const g3dVector& v) {m_SecondaryDirection = v;}

    /////////////////////////
    // ArrowGlyph Customization methods
    void SetHeadType(gruHEAD_TYPE eType) { m_eHeadType = eType; }
    void SetPrimaryColor(const g3dColor& c) { SetColor(c); }
    void SetSecondaryColor(const g3dColor& c) { m_clrSecondary = c; }

    // if true then depth test will be used at all times
    void UseDepthTest(bool b) { m_bUseDepthTest = b; }

    // Thin out Bunched arrows
    void SetThinOut(bool b) { m_thinBunched = b; }

    /////////////////////////
    // Draw methods
    virtual void DrawWire(gdrRenderer&, bool viewDynamics = false) const;
    void DrawWireCommon(gdrRenderer& r, float srp, float len) const
    {
        DrawCommon(r, m_positions, m_directions,
            srp, m_fHeadRadiusPercent, m_fStemLengthPercent, len, true, false);
    }
    void DrawFillCommon(gdrRenderer& r, float srp, float len) const
    {
        DrawCommon(r, m_positions, m_directions,
            srp, m_fHeadRadiusPercent, m_fStemLengthPercent, len, false, false);
    }

protected:

    // Helper functions

    void ModifyArrowParams(float& hrp, float& slp, float len) const;

    // Assumes color is already set on the renderer
    virtual void DrawHead(gdrRenderer& r, g3dXForm* pxM,
        const gruCone* pHead,
        float len, float hrp, float slp,
        bool bIsWire, bool bViewDynamics) const;

private:

    gruHEAD_TYPE m_eHeadType; // 128, 32

    g3dColor m_clrSecondary; // 132

    // if true then depth test will be used at all times
    bool m_bUseDepthTest; // 148

    // if true then will not draw too many arrows when bunched on screen
    bool m_thinBunched; // 149

    // constants
    static const float m_cfStdLength;
};

#endif  // #ifdef gruArrowGlyph_h