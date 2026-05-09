/* -*- mode: c++ -*- */
#ifndef g3dMarker_h
#define g3dMarker_h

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

//
// Class definition
//

class g3dMarker
{
public:

    g3dMarker();
    g3dMarker(g3dMarkerEnum m) : marker(m) {}
    g3dMarker(const g3dMarker& obj) : marker(obj.marker) {}
    g3dMarker& operator=(const g3dMarker&);
    ~g3dMarker();

    int operator==(const g3dMarker& obj) const { return (marker == obj.marker); }
    int operator!=(const g3dMarker& obj) const { return !operator==(obj); }

    // Access
    void SetMarker(g3dMarkerEnum m) { marker = m; }
    g3dMarkerEnum GetMarker() const { return marker; }

private:

    g3dMarkerEnum marker;
};

#endif  // #ifdef g3dMarker_h