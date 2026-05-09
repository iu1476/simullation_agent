/* -*- mode: c++ -*- */
#ifndef gruArrow_h
#define gruArrow_h

//
// Includes
//

// begin local includes

#include <cowListFloat.h>
#include <g3dPoint.h>
#include <g3dVector.h>
#include <g3dColor.h>

//
// Forward declarations
//

class g3dRay;
class g3dXForm;
class gdrRenderer;
class gruCone;

//
// Class definition
//


class gruArrow
{
public:

    enum gruSTEM_TYPE { Line = 0, Cylinder = 1 };

    gruArrow();
    gruArrow(const g3dRay&);
    gruArrow(const g3dPoint&, const g3dVector&);
    gruArrow(const g3dListPoint&, const g3dListVector&);
    gruArrow(const gruArrow&);
    virtual ~gruArrow();

    virtual gruArrow* Copy() const;

    /////////////////////////
    // Add methods
    void Add(const g3dPoint&, const g3dVector&);

    /////////////////////////
    // Arrow geometry
    void SetPosition(const g3dPoint& p) { m_positions.Get(0) = p; }
    void SetPositions(const g3dListPoint& p) { m_positions = p; }
    void SetDirection(const g3dVector& v) { m_directions.Get(0) = v; }
    void SetDirections(const g3dListVector& v) { m_directions = v; }
    void Set(const g3dRay& ray);
    void SetLengthMM(bool bTreatLengthAsMM) { m_bLengthMM = bTreatLengthAsMM; }
    bool GetLengthMM() { return m_bLengthMM; }

    /////////////////////////
    // Display options
    void ShowStem(bool b) { m_bShowStem = b; }
    void ShowHead(bool b) { m_bShowHead = b; }
    void Displace(bool b) { m_bDisplace = b; }
    void SetStemType(gruSTEM_TYPE eType) { m_eStemType = eType; }
    gruSTEM_TYPE GetStemType() { return m_eStemType; }

    /////////////////////////
    // Draw methods
    virtual void DrawWire(gdrRenderer& r, bool bViewDynamics = false) const
    {
        DrawCommon(r, m_positions, m_directions,
            m_fStemRadiusPercent,
            m_fHeadRadiusPercent, m_fStemLengthPercent,
            -1.0f, true, bViewDynamics);
    }
    void DrawStdWire(gdrRenderer& r) const
    {
        DrawCommon(r, m_positions, m_directions,
            m_cfStdStemRadius, m_cfStdHeadRadius, m_cfStdStemLength,
            m_bLengthMM ? m_cfStdLengthMM : m_cfStdLength, true, false);
    }
    void DrawWireCommon(gdrRenderer& r, float srp, float hrp,
        float slp, float len = -1.0f) const
    {
        DrawCommon(r, m_positions, m_directions,
            srp, hrp, slp, len, true, false);
    }

    virtual void DrawFill(gdrRenderer& r) const
    {
        DrawCommon(r, m_positions, m_directions,
            m_fStemRadiusPercent, m_fHeadRadiusPercent, m_fStemLengthPercent,
            -1.0f, false, false);
    }
    void DrawStdFill(gdrRenderer& r) const
    {
        DrawCommon(r, m_positions, m_directions,
            m_cfStdStemRadius, m_cfStdHeadRadius, m_cfStdStemLength,
            m_cfStdLength, false, false);
    }
    void DrawFillCommon(gdrRenderer& r, float srp, float hrp,
        float slp, float len = -1.0f) const
    {
        DrawCommon(r, m_positions, m_directions,
            srp, hrp, slp, len, false, false);
    }

    // Arrow Customization methods
    void SetStemRadiusPercent(float r);
    void SetHeadRadiusPercent(float r);
    void SetStemLengthPercent(float r);
    void SetColor(const g3dColor& clr) { m_clrPrimary = clr; }
    void SetNumConeFacets(int ncf) { if (ncf > 4) m_nNumConeFacets = ncf; }

    void ResetStemRadiusPercent() { m_fStemRadiusPercent = m_cfStdStemRadius; }
    void ResetHeadRadiusPercent() { m_fHeadRadiusPercent = m_cfStdHeadRadius; }
    void ResetStemLengthPercent() { m_fStemLengthPercent = m_cfStdStemLength; }

    /////////////////////////////////
    // Retrieval Methods
    g3dPoint   GetPosition() const { return m_positions.ConstGet(0); }
    g3dVector  GetDirection() const { return m_directions.ConstGet(0); }

    bool        GetShowStem() const { return m_bShowStem; }
    bool        GetShowHead() const { return m_bShowHead; }
    bool        GetDisplace() const { return m_bDisplace; }

    float       GetStemRadius() const { return m_fStemRadiusPercent; }
    float       GetHeadRadius() const { return m_fHeadRadiusPercent; }
    float       GetStemLength() const { return m_fStemLengthPercent; }

    g3dColor   GetColor() const { return m_clrPrimary; }

    int       GetNumConeFacets() const { return m_nNumConeFacets; }

protected:

    virtual void DrawCommon(gdrRenderer& r,
        const g3dListPoint& pts,
        const g3dListVector& dirs,
        float srp,  // stem radius percent
        float hrp,  // head radius percent
        float slp,  // stem length percent
        float len,
        bool  bIsWire,
        bool  bViewDynamics) const;

    virtual void ModifyArrowParams(float& hrp, float& slp, float len) const;

    // Assumes color is already set on the renderer
    virtual void DrawHead(gdrRenderer& r, g3dXForm* pxM,
        const gruCone* pHead,
        float len, float hrp, float slp,
        bool bIsWire, bool bViewDynamics) const;

    g3dListPoint        m_positions; // 8
    g3dListVector       m_directions; // 40
    gruSTEM_TYPE        m_eStemType; // 88, 22
    bool                 m_bShowStem; // 92
    bool                 m_bShowHead; // 93
    bool                 m_bDisplace; // 94
    bool                 m_bLengthMM; // 95 Length will be treated as millimeters
    g3dColor            m_clrPrimary; // 96, 24

    float                m_fStemRadiusPercent; // 112, 28
    float                m_fHeadRadiusPercent; // 116, 29
    float                m_fStemLengthPercent; // 120, 30

    int                  m_nNumConeFacets; // 124, 31

    static const float   m_cfStdStemRadius; // 
    static const float   m_cfStdHeadRadius;
    static const float   m_cfStdStemLength;
    static const int     m_cnStdNumConeFacets;
    static const float   m_cfStdLengthMM;
    static const float   m_cfStdLength;

#if 0
    gruArrow& operator=(const gruArrow&);
    gruArrow& operator=(gruArrow const&);
    int operator==(const gruArrow&) const;
    int operator!=(const gruArrow&) const;
#endif
};

#endif  // #ifdef gruArrow_h