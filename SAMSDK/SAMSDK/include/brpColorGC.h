/* -*- mode: c++ -*- */
#ifndef brpColorGC_h
#define brpColorGC_h

// A brpColorGC holds all the setting for colors, in
// one convenient package.

// Begin local includes
#include <qglobal.h>
#include <g3dColor.h>

// End local includes

class brpPDO;
class brpDisplayEditor;

// Constants 
static const int brp_MAX_REG_COLOR_NUM = 255;

class brpColorGC
{
public:
    
    brpColorGC();
    brpColorGC(const g3dColor& bodyColor);
    ~brpColorGC();

    brpColorGC(const brpColorGC&);
    brpColorGC& operator=(const brpColorGC&);

    int ColorIndex(const g3dColor&);

    ///////////////////////////////////////////////////////////////////
    // Display settings
    //

    void SetBodyColor(const g3dColor&);
    const g3dColor& BodyColor() const;

    // Highlight color settings: HighlightColor [g3dRed]
    void SetHighlightColor(const g3dColor&);
    const g3dColor& HighlightColor() const;

    void SetRegularColor(uint colornum, const g3dColor&);
    void SetDisplayDefaults();

    ///////////////////////////////////////////////////////////////////
    // Private section contains only data members.
private:

    friend class brpPDO;
    friend class brpDisplayEditor;

    g3dColor regularColor[brp_MAX_REG_COLOR_NUM + 1];
    int userSet[brp_MAX_REG_COLOR_NUM + 1];
};  

#endif /* brpColorGC_h */
