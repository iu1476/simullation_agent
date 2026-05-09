// -*- Mode: C++ -*-
#ifndef fspTextFont_h
#define fspTextFont_h

// begin local includes
#include <fspFontDescription.h>
#include <fspFontSize.h>
#include <cowCountedHld.h>

//
// Class definition
//
class fspTextFont
{
public:

    fspTextFont(const fspFontDescription& desc);
    virtual ~fspTextFont();

    // Returns the font description that was passed to this font upon creation.
    const fspFontDescription& GetDescription() const
    {
        return m_Description;
    }

    // NOTICE:  All 'fResIn[XY]' units are Pixels per Inch

    ////////////////////////
    // Basic Font management

    // Creates a bitmap cache for the given size of the font.
    bool CacheSize(
        const float fPoints,
        const float fResInX,
        const float fResInY
    );

    // Deletes bitmaps for the given font size; leaves metrics and outlines.
    bool StripCache(
        const float fPoints,
        const float fResInX,
        const float fResInY
    );

    // Removes all information pertaining to the given size.
    // Returns the number of sizes that are still present in this font.
    int ReleaseSize(
        const float fPoints,
        const float fResInX,
        const float fResInY
    );

    ////////////////////////
    // Font utilities

    float GetWidth(
        const float fPoints,
        const float fResInX,
        const float fResInY,
        const uint* szText
    );

    float GetHeight(
        const float fPoints,
        const float fResInX,
        const float fResInY,
        const uint* szText,
        float& descent
    );

    bool GetBitmapBounds(
        float points, float resX, float resY, const uint* text,
        float& xmin, float& xmax, float& ymin, float& ymax);

    bool GetGrayscaleBounds(
        float points, float resX, float resY, const uint* text,
        float& xmin, float& xmax, float& ymin, float& ymax);

    fspBitmapPtr GetGlyph(
        const float fPoints,
        const float fResInX,
        const float fResInY,
        const uint c,
        bool substitute = true
    );
    /*
    fspGrayscalePtr GetGrayscaleGlyph(
        const float fPoints,
        const float fResInX,
        const float fResInY,
        const uint c,
        bool substitute = true
    );
    */

    void GetOutlineScale(
        const float fPoints,
        const float fResInX,
        const float fResInY,
        float& fScaleX,
        float& fScaleY
    );

    float GetOutlineWidth(
        const float fResInX,
        const float fResInY,
        const uint* szText
    );

    bool GetOutlineHeight(
        const float fResInX,
        const float fResInY,
        const uint* szText,
        float& fAscent,
        float& fDescent
    );

    fspOutlinePtr GetOutlineGlyph(
        const float fResInX,
        const float fResInY,
        const uint c,
        bool substitute = true
    );

    float GetOutline(
        const float fResInX,
        const float fResInY,
        const unsigned int c,
        uint* numContours,              // OUT: Length of puLengths array
        uint* numVertices,              // OUT: 1/2 length of pfVertices array (need 2 values per vertex)
        const uint** puLengths,         // OUT: Length of each contour
        const float** pfVertices        // OUT: Concatenated vertices of contours
    );

    float GetFill(
        const float fResInX,
        const float fResInY,
        const unsigned int cChar,
        uint* numTriangles,             // OUT: Number of triangles
        const float** ppfVertices2D     // OUT: 2D Vertices of the triangles
    );

protected:

    // Creates a font size object for this font.
    virtual fspFontSizePtr MakeFontSize(
        float fPoints,
        float fResInX,
        float fResInY
    ) = 0;

private:
    fspFontSizePtr GetSize(float fPoints, float fResInX, float fResInY);
    fspFontSizePtr GetCachedSize(float fPoints, float fResInX, float fResInY) const;
    void InsertSize(const fspFontSizePtr& size);
    fspFontSizePtr GetOutlineSize(float fResInX, float fResInY);
protected:

    // Use the CreateFont factory function.
    fspTextFont() {}
    fspListFontSize m_Sizes; // 8
    fspFontDescription m_Description; // 40
    uint m_Style; // 76

private:
    fspTextFont(const fspTextFont&);
    fspTextFont& operator=(const fspTextFont&);
};

COWCOUNTEDHLD_DECL(fspTextFont, fspTextFontPtr);

#endif