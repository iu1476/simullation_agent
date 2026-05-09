/* -*- mode: c++ -*- */
#ifndef g3dBitmap_h
#define g3dBitmap_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes
#include <qglobal.h>
#include <g3dTypes.h>

//
// Forward declarations
//

//
// Class definition
//



class g3dBitmap
{
public:
    g3dBitmap();   // Default is a blank 8x8 bitmap.
    ~g3dBitmap();

    const g3dBitmap& operator=(const g3dBitmap&);

    int operator==(const g3dBitmap&) const;
    int operator!=(const g3dBitmap&) const;

    ////////////////////
    // Read Bitmap
    //
    // DNOTE: WARNING: There is no bounds check for 'GetBit'
    int   GetWidth()   const { return width; }
    int   GetHeight()  const { return height; }
    float GetXOrigin() const { return xOrigin; }
    float GetYOrigin() const { return yOrigin; }
    float GetDX()      const { return dx; }
    float GetDY()      const { return dy; }
    int   GetBit(int x, int y) const;
    const uint* GetData()    const { return bits; }
    const uchar* GetBits()    const { return cbits; }
    uchar* GetBitsPtr() const { return cbits; }

public:
    ////////////////////
    // Creating bitmaps.
    //
    // DNOTE: WARNING: Only 'SetSize' does a check on the arguments (they
    //                 must both be > 0). The other Set methods do not check
    //                 if x, y against (0,0), (width, height).
    void SetSize(int w, int h, bool bIs32 = true, bool bAllocate = true); // does an implicit "Clear"
//    void SetRow(int y, const int *bits);  // one bit per array element
//    void SetRow(int y, const uint *bits); // bits are mapped one to one
    void SetBit(int x, int y, int bit);
    void SetOrigin(float x, float y) { xOrigin = x; yOrigin = y; }
    void SetOffset(float deltax, float deltay) { dx = deltax; dy = deltay; }

    void SetMarker(g3dMarkerEnum, int size);

private:

    int     width; // 0, 0
    int     height; // 4, 1
    float   xOrigin; // 8, 2
    float   yOrigin; // 12, 3
    float   dx; // 16, 4
    float   dy; // 20, 5
    int     sz; // 24, 6
    uint* bits; // 32, 4
    uchar* cbits; // 40, 5 Data pointer when bitmap is for text

    ////////////////////
    // Utilities
    void Circle(int sz);
    void Square(int sz);
    void Cross(int sz);
    void Point(int sz);

    void XMarker(int sz);
    void Slash(int sz);
    void FilledCircle(int sz);
    void FilledSquare(int sz);
    void Tri(int sz);
    void FilledTri(int sz);
    void Diamond(int sz);
    void FilledDiamond(int sz);

    void PerpMarker(int sz);

    // Disable copy constructor to avoid allocating dynamic resources
    // on constructors
    g3dBitmap(const g3dBitmap&);
};

#endif  // #ifdef g3dBitmap_h
