/* -*- mode: c++ -*- */
#ifndef medMovie_h
#define medMovie_h


// Begin local includes
#include <sesCPrintCmdKeyword.h>

// End local includes

//
// Forward declarations
//
class QString;
class anmFImage;

class medMovie
{
public:
    medMovie();

    virtual ~medMovie();

    virtual sesCMovieFormatEnm GetFormat() = 0;
    virtual int FrameNumb() = 0;

    virtual int   GetWidth() = 0;
    virtual int   GetHeight() = 0;

    virtual const QString& GetName() const = 0;

    // This will fail if the size is changed after a frame is added.
    virtual bool  SetMovieDimensions(int width, int height) = 0;

    // The RGB or RGBA data for a raster frame.  It is assumed to
    // include data for the entire frame:
    //		width * height * (nSize/nBytesPerPixel)
    // The nBytesPerPixel will typically be 3 (rgb) or 4 (rgba).
    //
    // For VRML, the frame is always NULL.
    virtual bool AppendFrame(anmFImage* pFrame) = 0;
};

#endif  // #ifdef medMovie_h