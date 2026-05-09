/* -*- mode: c++ -*- */
#ifndef gdrSketchGC_h
#define gdrSketchGC_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes
#include <QString>
#include <g3dTypes.h>

//
// Forward declarations
//

class gdrRenderer;

//
// Class definition
//


class gdrSketchGC
{
public:
    
    gdrSketchGC();
    bool operator==(const gdrSketchGC&) const;
    bool operator!=(const gdrSketchGC&) const;

    ///////////////////
    // Attributes
    float markerSize; // 0, 0
    float pointSize; // 4, 1
    float lineSize; // 8, 2
    QString textFont; // 16, 2; 24, 3
    g3dSketchPaletteEnum sketchColor; // 32, 8

    ///////////////////
    // Utils
    void SetDefaults();
    void Flush(gdrRenderer&) const;

    ///////////////////
    // Defaults
    static float DefMarkerSize() { return 2.0f; }
    static float DefPointSize()  { return 0.0f; }  // sentinal for min size
    static float DefLineSize()   { return 0.0f; }  // sentinal for min size
    static QString DefTextFont()   { return "Default"; } 
    static g3dSketchPaletteEnum DefSketchColor() {return g3d_SketchSelected;}
};

#endif  // #ifdef gdrSketchGC_h
