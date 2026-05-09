/* -*- mode: c++ -*- */
// Based on gruArrow
#ifndef gruDisc_h
#define gruDisc_h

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


class gruDisc
{
public:
    gruDisc();
    gruDisc(const g3dRay&);
    gruDisc(const g3dPoint&, const g3dVector&, float coneR, float crossRadiusPercent = 1.0f);
    gruDisc(const g3dListPoint&, const g3dListVector&, float coneR, float crossRadiusPercent = 1.0f);
    ~gruDisc();

    virtual gruDisc* Copy() const;

    /////////////////////////
    // Add methods
    void Add(const g3dPoint&, const g3dVector&);

    /////////////////////////
    // geometry
    void SetPosition(const g3dPoint& p) { m_positions.Get(0) = p; }
    void SetPositions(const g3dListPoint& p) { m_positions = p; }
    void SetDirection(const g3dVector& v) { m_directions.Get(0) = v; }
    void SetDirections(const g3dListVector& v) { m_directions = v; }
    void Set(const g3dRay& ray);
    void SetLengthMM(bool bTreatLengthAsMM) { m_bLengthMM = bTreatLengthAsMM; }
    bool GetLengthMM() { return m_bLengthMM; }

    /////////////////////////
    // Display options

    /////////////////////////
    // Draw methods
    virtual void DrawWire(gdrRenderer& r, bool bViewDynamics = false) const
    {
        DrawCommon(r, m_positions, m_directions, bViewDynamics);
    }
    void DrawStdWire(gdrRenderer& r) const
    {
        DrawCommon(r, m_positions, m_directions, false);
    }
    void DrawWireCommon(gdrRenderer& r, float srp,
        float len = -1.0f) const
    {
        DrawCommon(r, m_positions, m_directions, false);
    }

    virtual void DrawFill(gdrRenderer& r) const
    {
        DrawCommon(r, m_positions, m_directions, false);
    }
    void DrawStdFill(gdrRenderer& r) const
    {
        DrawCommon(r, m_positions, m_directions, false);
    }
    void DrawFillCommon(gdrRenderer& r, float srp,
        float len = -1.0f) const
    {
        DrawCommon(r, m_positions, m_directions, false);
    }

    // Customization methods
    void SetColor(const g3dColor& clr) { m_clrPrimary = clr; }
    void SetNumConeFacets(int ncf) { if (ncf > 4) m_nNumConeFacets = ncf; }
    void SetConeRadius(float coneR) { m_fConeRadius = coneR; }
    void SetCrossRadiusPercent(float crp) { m_fCrossRadiusPercent = crp; }

    /////////////////////////////////
    // Retrieval Methods
    g3dPoint GetPosition() const { return m_positions.ConstGet(0); }
    g3dVector GetDirection() const { return m_directions.ConstGet(0); }

    g3dColor GetColor() const { return m_clrPrimary; }

    float GetConeRadius() const { return m_fConeRadius; }
    bool GetCrossRadiusPercent() const { return m_fCrossRadiusPercent; }
    int GetNumConeFacets() const { return m_nNumConeFacets; }

protected:

    virtual void DrawCommon(
        gdrRenderer& r,
        const g3dListPoint& pts,
        const g3dListVector& dirs,
        bool  bViewDynamics
    ) const;

    g3dListPoint        m_positions;
    g3dListVector       m_directions;

    bool                 m_bLengthMM;	// Length will be treated as millimeters
    g3dColor            m_clrPrimary;

    float                m_fConeRadius;
    int                  m_nNumConeFacets;
    float                m_fCrossRadiusPercent;

    static const int     m_cnStdNumConeFacets;
    static const float   m_cfStdLengthMM;
    static const float   m_cfStdLength;
};


#endif  // #ifdef gruDisc_h