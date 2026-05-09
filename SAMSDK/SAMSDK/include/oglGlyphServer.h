/* -*- mode: c++ -*- */
#ifndef oglGlyphServer_h
#define oglGlyphServer_h

//
// Includes
//

// begin local includes


#include <gdrTypes.h>
#include <g3dPoint.h>

//
// Forward declarations
//

class QString;
class g3dMarker;

//
// Class definition
//


class oglGlyphServer
{
public:

    oglGlyphServer();
    virtual ~oglGlyphServer();

    virtual void  TextFont(const QString&) = 0;
    virtual void  PrecisionText(bool) = 0;
    virtual void  MarkerSize(float sizeMM, int minPixels = 0) = 0;
    virtual float GetMarkerPixelSize() = 0;

    virtual void  String(const QString&,
        const g3dPoint&,
        gdrPositionEnum,
        bool) = 0;
    virtual void  Strings(const QString*,
        const g3dPoint*,
        int,
        gdrPositionEnum) = 0;
    virtual void  Marker(const g3dMarker&,
        const g3dPoint&,
        gdrPositionEnum) = 0;
    virtual void  Markers(const g3dMarker&,
        const g3dListPoint&,
        int   nStart,
        int   nCount,
        gdrPositionEnum) = 0;

    virtual float GetWidth(const QString&) = 0;
    virtual float GetWidth(const g3dMarker&) = 0;
    virtual float GetHeight(const QString&, float* descent) = 0;
    virtual float GetHeight(const g3dMarker&) = 0;

private:
};

#endif  // #ifdef oglGlyphServer_h