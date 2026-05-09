/* -*- mode: c++ -*- */
#ifndef gdrBaseRenderer_h
#define gdrBaseRenderer_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes
#include <g3dTypes.h>

//
// Forward declarations
//

class QString;
class g3dStudio;


//
// Class definition
//


class gdrBaseRenderer
{
public:

    // Attributes - sizes are in MM
    virtual void MarkerSize(float fMarkerSizeMM, int nMinPixels = 0) = 0;
    virtual void PointSize(float fPointSizeMM) = 0;
    virtual void LineSize(float fLineSizeMM) = 0;
    virtual void LineStyle(g3dLineStyleEnum eLineStyle) = 0;
    virtual void TextFont(const QString& textFont) = 0;
    virtual void PrecisionText(bool  bPrecisionText) = 0;
    virtual bool TextAngle(float fTextAngle) = 0;
    virtual void DepthTest(bool bDepthTest) = 0;

    virtual void setAnnotationsFlag(bool bFlag) {}
    virtual bool IsAnnotation() { return false; }

};


#endif  // #ifdef gdrBaseRenderer_h