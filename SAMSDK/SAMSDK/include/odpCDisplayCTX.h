/* -*- mode: c++ -*- */
#ifndef odpCDisplayCTX_h
#define odpCDisplayCTX_h

//
// Begin Local Includes
//
#include <odpCGenericPlotCTX.h>

//
// Forward Declarations
//
class omuPrimitive;

//
// SECTION: Class definition
//
class odpCDisplayCTX : public odpCGenericPlotCTX
{
public:
    odpCDisplayCTX();
    odpCDisplayCTX(const odpCDisplayCTX& context);
    ~odpCDisplayCTX();

    const odpCDisplayCTX& operator=(const odpCDisplayCTX& context);
    bool operator==(const odpCDisplayCTX&) const;
    bool operator!=(const odpCDisplayCTX&) const;

    // These two methods are used to track whether the object has been used
    // to create a plot.

    // Get methods
    bool HasUndeformed() const { return m_plotState & odpC_UNDEF_MASK; }
    bool HasDeformed() const { return m_plotState & odpC_DEF_MASK; }

    bool Contours() const { return m_plotState & odpC_CONTOUR_MASK; }
    bool ContoursOnDef() const { return m_plotState & odpC_CONTOURS_ON_DEF; }
    bool ContoursOnUndef() const { return m_plotState & odpC_CONTOURS_ON_UNDEF; }

    bool Symbols() const { return m_plotState & odpC_SYMBOL_MASK; }
    bool SymbolsOnDef() const { return m_plotState & odpC_SYMBOLS_ON_DEF; }
    bool SymbolsOnUndef() const { return m_plotState & odpC_SYMBOLS_ON_UNDEF; }

    bool Orient() const { return m_plotState & odpC_ORIENT_MASK; }
    bool OrientOnDef() const { return m_plotState & odpC_ORIENT_ON_DEF; }
    bool OrientOnUndef() const { return m_plotState & odpC_ORIENT_ON_UNDEF; }

    // Set methods
    bool SetPlotState(int ps);
    void Reset();

    // Get methods
    int PlotState() const { return m_plotState; }
    omuPrimitive* PlotStatePyt() const;

    bool EqualAttributes(const odpCDisplayCTX&) const;

    void GeneratePlotCommand(QString&) const;
    void GenerateSummary(QString&) const;

private:
    void ComputeLength();

    int m_plotState; // 16, 4
    int m_length; // 20, 5
};

#endif