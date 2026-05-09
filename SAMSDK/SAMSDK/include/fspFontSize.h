// -*- Mode: C++ -*-
#ifndef fspFontSize_h
#define fspFontSize_h
// Begin local includes
#include <fspBitmap.h>
/*
#include <fspGrayscale.h>
*/
#include <fspOutline.h>
#include <fspFontDescription.h>

#include <cowCountedHld.h>
#include <cowList.h>

class fspFontSize;

COWCOUNTEDHLD_DECL(fspFontSize, fspFontSizePtr);
COWLIST_DECL(fspFontSizePtr, fspListFontSize);


// Class handling glyph bitmaps for a face.
class fspFontSize
{
public:

    // resX and resY are in pixels/inch
    fspFontSize(const fspFontDescription& desc, float points, float resX, float resY);
    virtual ~fspFontSize();

    void CacheGlyphs(bool value);

    bool IsSize(float points, float resX, float resY) const;

    // This functions will compute bounds for the given zero-terminated
    // Unicode string, if rendered with this font size.
    void GetBitmapBounds(const uint* str, float& xmin, float& xmax, float& ymin, float& ymax);
    void GetGrayscaleBounds(const uint* str, float& xmin, float& xmax, float& ymin, float& ymax);

    float GetWidth(uint ch);
    bool GetHeight(uint ch, float& ascent, float& descent);
    float GetOutlineWidth(uint ch);
    bool  GetOutlineHeight(uint text, float& ascent, float& descent);

    float GetPixelX() const;
    float GetPixelY() const;
    float GetPoints() const { return m_Points; }
    float GetResX() const { return m_ResX; }
    float GetResY() const { return m_ResY; }

    fspBitmapPtr GetBitmap(uint ch, bool subst = true);

    /*
    fspGrayscalePtr GetGrayscale(uint ch, bool subst = true);
    */
    fspOutlinePtr GetOutline(uint ch, bool subst = true);

    void Strip();

protected:

    // The character code that will be used for missing glyphs.
    enum {
        MISSING_GLYPH = '?'
    };

    // Unconditionally create an object, return an empty pointer
    // if the character does not exist in the font, or in case of
    // an error.
    virtual fspBitmapPtr LoadBitmapInFsp(uint c) = 0;
    /*
    virtual fspGrayscalePtr LoadGrayscale(uint c) = 0;
    */
    virtual fspOutlinePtr LoadOutline(uint c) = 0;
protected:

    enum ControlPointTag
    {
        TAG_ON,
        TAG_OFF_CONIC,
        TAG_OFF_CUBIC
    };

    // A utility for derived classes:
    // Generates polyline outlines for the set of contours.
    bool DrawContours(
        int numContours,        // IN: number of contours
        const ushort* conEnds,  // IN: array with contour end point indices
        const float* points,    // IN: array of x and y coordinates of control points
        const uchar* flags,     // IN: array with control point tags
        uint& numVertices,      // OUT: total number polyline vertices
        uint* lengths,          // OUT: lengths of generated polylines
        float*& cvertices       // OUT: allocated array of x and y coordinates of polyline vertices
    ) const;

private:

    fspBitmapPtr GetSubstituteBitmap(uint c) const;
    /* todo
    fspGrayscalePtr GetSubstituteGrayscale(uint c) const;
    */
    fspOutlinePtr GetSubstituteOutline(uint c) const;
private:

    bool m_CacheGlyphs; // 8, 8

    fspFontDescription m_Description; // 16

    float m_Points;     // 56, 14 size in points
    float m_ResX;       // 60, 15 pixels/inch
    float m_ResY;       // 64, 16 pixels/inch

    fspBtreeUintBitmapPtr m_BitmapCache;       // 72 Maps UCS-4 code points to bitmaps
    /* todo
    fspBtreeUintGrayscalePtr m_GrayscaleCache; // 104 Maps UCS-4 code points to grayscale images
    */
    fspBtreeUintOutlinePtr m_OutlineCache;     // 136 Maps UCS-4 code points to outlines.

    float m_AsciiWidth[96];   // 168 Cache widths of ASCII characters 32-127
};

#endif