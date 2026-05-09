/* -*- mode: c++ -*- */
#ifndef fspFontServer_h
#define fspFontServer_h

//
// Includes
//

// begin local includes
#include <QString>

#include <omiSingleton.h>
#include <fspBitmap.h>
/* todo
#include <fspGrayscale.h>
#include <fspOutline.h>
*/
#include <fspFontDescription.h>
#include <fspTextFont.h>
#include <cowBtreeString2String.h>

//
// Forward declarations
//

struct fspFontList
{
    int   	nFoundIdx;  // Indicates order in which fonts were located
    QString	sFamily;    // Family name of typeface (with extensions)
    QString	sName;	    // Family name (without extensions)
    QString	sFont;	    // X11 font name
    QString	sPath;	    // Path to typeface file
    struct
    {
        ushort	bProportional : 1;
        // Weight
        ushort	bMedium : 1;
        ushort	bBlack : 1;
        ushort	bBold : 1;
        ushort	bBook : 1;
        ushort	bDemibold : 1;
        ushort	bDemi : 1;
        ushort	bLight : 1;
        ushort	bRegularW : 1;
        ushort	bSemibold : 1;

        // Slant
        ushort	bRegular : 1;
        ushort	bItalic : 1;
        ushort	bOblique : 1;

        // Width
        ushort	bNormal : 1;
        ushort	bCondensed : 1;
        ushort	bNarrow : 1;
        ushort	bSemicondensed : 1;
    } info; 	    	    // Information
};

//
// Class definition
//


class fspFontServer : public omiSingleton<fspFontServer>
{
    friend class omiSingleton<fspFontServer>;
    fspFontServer();

public:

    ~fspFontServer();

    ////////////////////////
    // Register display
    void Init();

    ////////////////////////
    // Basic Font management
    uint LoadFont(const QString& sFontString, const float fCurResMMx = 0.f, const float fCurResMMy = 0.f,
        bool bCache = true, bool bTemporary = false);
    uint LoadDefaultFont(const float fCurResMMx, const float fCurResMMy, bool bCache = true, bool bTemporary = false);
    void StripCache(uint uFontID);	// Only save metrics
    void UnloadFont(uint uFontID);
    void UnloadTemporaryFonts(void);

    fspListFontDescription GetFontList();

    ////////////////////////
    // Font utilities

    // Notes:
    // - single characters are given as Unicode UCS-4 values
    // - "const uint *text" arguments are zero-terminated Unicode UCS-4 strings.
    // - "const QString &str" are encoded in the current locale.
    
    bool GetFontInfo(uint uFontID, fspFontDescription* desc, float* pointSize) const;
    
    fspBitmapPtr GetBitmap(uint uFontID, unsigned int c);
    /*todo
    fspGrayscalePtr GetGrayscale(uint uFontID, unsigned int c);
    */
    // Returns width of the given string.
    // The result is not accurate: use GetStringBounds/GetSmoothStringBounds instead.
    float GetWidth(uint uFontID, const QString& str, float fCurResMMx = 0.f, float fCurResMMy = 0.f) const;
    float GetWidth(uint uFontID, const uint* text, float fCurResMMx = 0.f, float fCurResMMy = 0.f) const;

    // Returns height of the given string.
    // The result is not accurate: use GetStringBounds/GetSmoothStringBounds instead.
    float GetHeight(uint uFontID, const QString& str, float fCurResMMx = 0.f, float fCurResMMy = 0.f,
        float* descent = 0) const;
    float GetHeight(uint uFontID, const uint* text, float fCurResMMx = 0.f, float fCurResMMy = 0.f,
        float* descent = 0) const;

    // Returns the bounding box of all characters when rendered starting at the origin (0,0).
    bool GetStringBounds(uint uFontID, const QString& text, float& xmin, float& xmax, float& ymin, float& ymax);
    bool GetStringBounds(uint uFontID, const uint* text, float& xmin, float& xmax, float& ymin, float& ymax);

    // Renders an opaque string.
    /* todo
    fspGrayscalePtr String(uint uFontID, const QString&);
    fspGrayscalePtr String(uint uFontID, const uint* ucs, int len);
    */
    // Returns the bounding box of all characters when rendered starting at the origin (0,0).
    bool GetSmoothStringBounds(uint uFontID, const QString& text, float& xmin, float& xmax, float& ymin, float& ymax);
    bool GetSmoothStringBounds(uint uFontID, const uint* text, float& xmin, float& xmax, float& ymin, float& ymax);

    // Renders an antialiased string.
    /* todo
    fspGrayscalePtr SmoothString(uint uFontID, const QString&);
    fspGrayscalePtr SmoothString(uint uFontID, const uint* ucs, int len);
    */
    // Retrieves scales transforming outline coordinates to points.
    bool GetOutlineScale(uint uFontID, float& fScaleX, float& fScaleY) const;

    // Retrieves the outline information for the given character. Returns the horizontal advance.
    // The returned arrays should not be deleted by the caller, they are owned by the font server.
    float GetOutline(
        uint uFontID,
        const unsigned int c,
        uint* numContours,              // OUT: Length of puLengths array
        uint* numVertices,              // OUT: 1/2 length of pfVertices array (need 2 values per vertex)
        const uint** puLengths,         // OUT: Length of each contour
        const float** pfVertices        // OUT: Concatenated vertices of contours
    );

    // Retrieves the triangulated outline for the given character. Returns the horizontal advance.
    // The returned array should not be deleted by the caller, it is owned by the font server.
    float GetFill(
        uint uFontID,
        const unsigned int cChar,
        uint* uNumTriangles,            // OUT: Number of triangles
        const float** ppfVertices2D     // OUT: 2D Vertices of the triangles
    );

    // Returns the width of the given string.
    float GetOutlineWidth(uint uFontID, const QString& str);
    float GetOutlineWidth(uint uFontID, const uint* text);

    // Retrieves the ascent and descent of the given string.
    bool GetOutlineHeight(uint uFontID, const QString& str, float& fAscent, float& fDescent);
    bool GetOutlineHeight(uint uFontID, const uint* text, float& fAscent, float& fDescent);

    fspBitmapPtr GetSubstituteBitmap(const fspFontDescription& desc, float pts, float resX, float resY, uint ch);
    /*todo
    fspGrayscalePtr GetSubstituteGrayscale(const fspFontDescription& desc, float pts, float resX, float resY, uint ch);
    fspOutlinePtr GetSubstituteOutline(const fspFontDescription& desc, float resX, float resY, uint ch);
    */
    static float GetDisplayPixelsPerMM_X();
    static float GetDisplayPixelsPerMM_Y();
private:

    //////////////////
    // Font Entries and tables
    enum { maxFonts = 256 };

    struct XFontEntry
    {
        XFontEntry() : fPointSize(0), fCurResInX(0), fCurResInY(0), bTemporary(false) {}
        ~XFontEntry();

        //////////////////
        // Basic font info

        fspTextFontPtr font; // 0, 0
        float fPointSize; // 16, 4
        float fCurResInX; // 20, 5
        float fCurResInY; // 24, 6
        bool  bTemporary; // 28
    };

    XFontEntry* xfont[maxFonts]; // 0

    cowBtreeString2String m_FontRenames; // 2048

    enum SubstituteStyle 
    {
        STYLE_NORMAL,
        STYLE_BOLD,
        STYLE_ITALIC,
        STYLE_BOLD_ITALIC,
        STYLE_COUNT
    };

    int m_NumSubstituteFonts[STYLE_COUNT]; // 2080, 520; 2084, 521; 2088, 522; 2092, 523
    fspTextFontPtr m_SubstituteFonts[STYLE_COUNT][3]; // 2096

    bool m_bT1Valid; // 2288
    bool m_bTTValid; // 2289
    bool m_bFixedScreenRes; // 2290
    float m_fScrINperPIXx; // 2292, 573
    float m_fScrINperPIXy; // 2296, 574

    //////////////////
    // Utilities
    static SubstituteStyle ToSubstitutionStyle(const fspFontDescription& desc);
    void LoadSubstitutionFonts();

    uint LoadFontImpl(
        const QString& sFontString,
        const float fCurResMMx,
        const float fCurResMMy,
        bool bCache,
        bool bTemporary,
        bool bAllowSubstitutions);

    // Returns an entry that can be used to allocate a font.
    uint FindFreeFontEntry();

    //////////////////////
    // Hidden
    fspFontServer(const fspFontServer&);
    fspFontServer& operator=(const fspFontServer&);
    int operator==(const fspFontServer&) const;
    int operator!=(const fspFontServer&) const;
};


#endif  // #ifdef fspFontServer_h