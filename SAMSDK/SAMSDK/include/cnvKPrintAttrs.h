///////////////////////////////////////////////////////////////////////////////
//
// cnvKPrintAttrs.h
// 
// Base Class for Print Attributes.  
// The formats PNG, TIFF, SVG, PS and EPS were used to design this base class.
//

#ifndef cnvKPrintAttrs_h
#define cnvKPrintAttrs_h

//
// Begin Local Includes
//

#include <sesCSymConst.h>

//
// Forward declarations 
//

class cnvKPrintAttrs;
class cnvKFormatAttrs;
class cnvKPSFormatAttrs;
class cnvKEPSFormatAttrs;
class cnvKPixelFormatAttrs;
class cnvKPageFormatAttrs;


//
// Class definition
//

class cnvKPrintAttrs
{
public:

    // Constructors, Destructor
    cnvKPrintAttrs();
    ~cnvKPrintAttrs();

    virtual void SetPrintAttrs(
        bool vpDec,
        bool vpBkGrnd,
        bool compass,
        sesCHardCopyColorEnm clr,
        bool delFiles,
        bool b256Color = true
    );

    void SetPrintCommand(const QString& cmd) { m_strPrintCommand = cmd; }

    //////////////////////////////////////////////////////////////
    // Retrieval Functions 

    bool                   GetDecoration() const { return m_bDecorations; }
    bool                   GetBackground() const { return m_bBackground; }
    bool                   GetCompass()    const { return m_bCompass; }
    bool                   GetDelFiles()   const { return m_bDelFiles; }
    bool                   Get256Color()   const { return m_b256Color; }
    sesCHardCopyColorEnm  GetColor()      const { return m_eColor; }

    QString GetPrintCommand()  const { return m_strPrintCommand; }

    /////////////////////////////////////////////////////////////
    // Format Attributes (PS, EPS, PNG, TIFF, SVG)

    cnvKPSFormatAttrs* PS() const { return m_pPsOptions; }
    cnvKEPSFormatAttrs* EPS() const { return m_pEpsOptions; }
    cnvKPixelFormatAttrs* PNG() const { return m_pPngOptions; }
    cnvKPixelFormatAttrs* TIFF() const { return m_pTiffOptions; }
    cnvKPageFormatAttrs* Page() const { return m_pPageOptions; }
    cnvKPixelFormatAttrs* SVG() const { return m_pSvgOptions; }

    bool AllocateResources();

private:
    void ReleaseResources();

    cnvKPSFormatAttrs* m_pPsOptions;
    cnvKEPSFormatAttrs* m_pEpsOptions;
    cnvKPixelFormatAttrs* m_pPngOptions;
    cnvKPixelFormatAttrs* m_pSvgOptions;
    cnvKPixelFormatAttrs* m_pTiffOptions;
    cnvKPageFormatAttrs* m_pPageOptions;

    bool                    m_bDecorations;
    bool                    m_bBackground;
    bool                    m_bCompass;
    bool                    m_bDelFiles;
    bool                    m_b256Color;
    sesCHardCopyColorEnm   m_eColor;

    QString              m_strPrintCommand;
    // command used if we are sending to printer
};

#endif  // #ifdef cnvKPrintAttrs_h
