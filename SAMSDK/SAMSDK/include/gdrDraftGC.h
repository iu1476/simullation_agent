/* -*- mode: c++ -*- */
#ifndef gdrDraftGC_h
#define gdrDraftGC_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes


#include <QString>
#include <g3dTypes.h>
#include <g3dColor.h>

//
// Forward declarations
//

class gdrRenderer;

//
// Class definition
//


class gdrDraftGC
{
public:

    gdrDraftGC();
    int operator==(const gdrDraftGC&) const;
    int operator!=(const gdrDraftGC&) const;

    ////////////////////
    // Attributes
    g3dColor color; // 0
    float markerSize; // 16, 4
    float pointSize; // 20, 5
    float lineSize; // 24, 6
    g3dLineStyleEnum  lineStyle; // 28, 7
    QString	textFont; // 32, 4; 40, 5

    ////////////////////
    // Modes
    bool cullBF; // 48
    bool precisionText; // 49
    bool writeDepth; // 50
    bool depthTest; // 51

    ////////////////////
    // Utils
    void SetDefaults();
    void SetModeDefaults();
    void SetAttributeDefaults();

    void Flush(gdrRenderer&) const;
    void FlushModes(gdrRenderer&) const;
    void FlushAttributes(gdrRenderer&) const;

    ////////////////////
    // Defaults
    static g3dColor DefColor() { return g3dColor(1.0, 1.0, 1.0); }  // white
    static float DefMarkerSize() { return 2.0; }
    static float DefPointSize() { return 0.0; } // sentinal for min size
    static float DefLineSize() { return 0.0; } // sentinal for min size
    static g3dLineStyleEnum DefLineStyle() { return g3d_SolidLine; }
    static QString DefTextFont() { return "Default"; }

    static bool DefCullBF() { return false; }
    static bool DefPrecisionText() { return false; }
    static bool DefWriteDepth() { return false; }
    static bool DefDepthTest() { return false; }
};

#endif  // #ifdef gdrDraftGC_h