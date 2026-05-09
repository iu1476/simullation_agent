/* -*- mode: c++ -*- */
#ifndef gdrPaintGC_h
#define gdrPaintGC_h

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
#include <g3dVector.h>
#include <gdrTypes.h>

//
// Forward declarations
//

class gdrRenderer;

//
// Class definition
//


class gdrPaintGC
{
public:

    gdrPaintGC();
    int operator==(const gdrPaintGC&) const;
    int operator!=(const gdrPaintGC&) const;

    ////////////////////
    // Attributes
    g3dColor                   color; // 0, 0; 4, 1; 8, 2; 12, 3 
    g3dVector                  normal; // 16, 4; 20, 5; 24, 6

    float                       markerSize; // 28, 7
    float                       pointSize; // 32, 8
    float                       lineSize; // 36, 9
    g3dLineStyleEnum           lineStyle; // 40, 10
    QString                  textFont; // 48, 8; 56, 7
    g3dColor                   colorBF; // 64, 16; 68, 17; 72, 18; 76, 19
    float                       shininessFF; // 80, 20
    float                       shininessBF; // 84, 21
    gdrSpecularMode            specularMode; // 88, 22
    g3dColor                   specularFF; // 92, 23; 96, 24; 100, 25; 104, 26
    g3dColor                   specularBF; // 108, 27; 112, 28; 116, 29, 120, 30

    /////////////////////
    // Modes
    bool                        lighting; // 124
    bool                        normalize; // 125
    bool                        distinguishBF; // 126
    bool                        twoSidedLighting; // 127
    bool                        cullBF; // 128
    bool                        depthTest; // 129
    bool                        antiAliasFacets; // 130
    bool                        precisionText; // 131
    bool                        polygonOffset; // 132
    bool                        writeDepth; // 133
    bool                        writeColor; // 134

    ////////////////////
    // Functions
    g3dCmpFuncEnum             depthFunc; // 136, 34

    ////////////////////
    // Utils
    void SetDefaults();
    void SetModeDefaults();
    void SetFunctionDefaults();
    void SetAttributeDefaults();

    void Flush(gdrRenderer&) const;
    void FlushModes(gdrRenderer&) const;
    void FlushFunctions(gdrRenderer&) const;
    void FlushAttributes(gdrRenderer&) const;

    ////////////////////
    // Defaults
    static g3dColor DefColor() { return g3dColor(1.0f, 1.0f, 1.0f); } // white
    static g3dVector DefNormal() { return g3dVector(0.0, 0.0, 1.0); }

    static float DefMarkerSize() { return 2.0f; }
    static float DefPointSize() { return 0.0f; } // sentinal for min size
    static float DefLineSize() { return 0.0f; } // sentinal for min size
    static g3dLineStyleEnum DefLineStyle() { return g3d_SolidLine; }
    static QString DefTextFont() { return "Default"; }
    static g3dColor DefColorBF() { return g3dColor(0.5f, 0.5f, 0.5f); }
    static float DefShininessFF() { return 1.0; }
    static float DefShininessBF() { return 1.0; }
    static gdrSpecularMode DefSpecularMode() { return (gdrSpecularMode)1; } // Bright specular

    // The SpecularFF and SpecularBF calls on the renderer are obsolete.
    // They are only kept around to enable the generation of old-style QA images.
    // Outside of running 'runqa', it is difficult to get them to have any effect.
    // DO NOT USE (in new code)!
    static g3dColor DefSpecularFF() { return g3dColor(0.0, 0.0, 0.0); }
    static g3dColor DefSpecularBF() { return g3dColor(0.0, 0.0, 0.0); }

    static bool DefLighting() { return false; }
    static bool DefNormalize() { return false; }
    static bool DefDistinguishBF() { return false; }
    static bool DefTwoSidedLighting() { return true; }
    static bool DefCullBF() { return false; }
    static bool DefDepthTest() { return false; }
    static bool DefAntiAliasFacets() { return false; }
    static bool DefPrecisionText() { return false; }
    static bool DefPolygonOffset() { return false; }
    static bool DefWriteDepth() { return true; }
    static bool DefWriteColor() { return true; }

    static g3dCmpFuncEnum DefDepthFunc() { return g3d_Less; }
};

#endif  // #ifdef gdrPaintGC_h