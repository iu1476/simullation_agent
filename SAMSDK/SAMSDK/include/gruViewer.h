/* -*- mode: c++ -*- */
#ifndef gruViewer_h
#define gruViewer_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// begin local includes

#include <g3dTypes.h>
#include <g3dXForm.h>
#include <g3dCamera.h>
#include <g3dSphere.h>
#include <g3dPoint.h>
#include <g3dVector.h>
#include <g3dColor.h>
#include <sesCCompassOptions.h>

//
// Forward declarations
//

class gdrRenderer;

//
// Class definition
//


class gruViewer
{
public:

    gruViewer();

    ////////////////////
    // Camera and viewport settings
    void SetViewport(float width, float height, float pixelAspectRatio);
    g3dCamera& Camera() { return m_camCur; }
    g3dSphere& Extent() { return m_spExtent; }
    void SetCompositeCamera(g3dCamera*);
    const g3dCamera& GetCamera() const { return m_camCur; }
    const g3dSphere& GetExtent() const { return m_spExtent; }
    const g3dCamera& GetStartCamera() const { return m_cStart; }
    void RestartCamera();

    ////////////////////
    // Dynamic viewing operations - coords are in vp coord sys (MM)
    void Begin(float x, float y, int nCompassMode = 0,
        sesCPlaneEnum eAxis = sesC_PlaneXZ,
        float fCompassScale = 1.0f);
    void Zoom(float x, float y, bool bAsMovie);
    void Rotate(float x, float y, bool bAsMovie);
    void Pan(float x, float y, bool bAsMovie);
    void Box(float x, float y);
    void Compass(float x, float y);
    void End();

    // Broken up rotate function for handling linked viewports
    float GetRotateVectors(float x, float y, g3dVector& v0, g3dVector& v1);
    void Rotate(g3dVector& v0, g3dVector& v1, bool bAsMovie, float fScale = 0.0f);

    // Broken up compass function for handling linked viewports
    int   GetCompassMode() { return m_nCompassMode; }
    float GetAxisRotate(float x, float y);
    void  CompassAxisRotate(float theta); // Theta is degrees between 0 and 360.


    ////////////////////
    // Static viewing ops
    void TwoPtZoom(float x0, float y0, float x1, float y1, bool bAsMovie);
    void Fit() { m_camCur.Fit(m_spExtent); }

    ////////////////////
    // Feedback
    void ShowWCBall(bool b = false) { m_bShowWCBall = b; }
    void ShowVPBall(bool b = false) { m_bShowVPBall = b; }
    void ShowArc(bool b = false) { m_bShowArc = b; }
    void ShowZoom(bool b = false) { m_bShowZoom = b; }
    void ShowPan(bool b = false) { m_bShowPan = b; }
    void ShowBox(bool b = false) { m_bShowBox = b; }
    void ShowNone();

    void ZoomHorizontal(bool b = true) { m_bZoomDragHorizontal = b; }

    void SetSketchColor(g3dSketchPaletteEnum clr) { m_clrSketch = clr; }
    void SetBaseColor(const g3dColor& clr) { m_clrBase = clr; }
    void SetHighlightColor(const g3dColor& clr) { m_clrHighlight = clr; }

    void Sketch(gdrRenderer&) const;
    void DrawWC(gdrRenderer&) const;
    void DrawVP(gdrRenderer&) const;

    void setRotationCenter(const g3dPoint& pick) { m_ptRotationCenter = pick; m_bUsingRotationCenter = true; }
    void unsetRotationCenter() { m_bUsingRotationCenter = false; }

    // Access to viewport width and height
    //
    float GetWidth() { return m_fWidth; }
    float GetHeight() { return m_fHeight; }


private:

    float          m_fWidth; // 0
    float          m_fHeight; // 4, 1
    g3dSphere     m_spExtent; // 8
    g3dCamera     m_cStart; // 28
    g3dVector     m_vStart; // 248, 62; 252, 63; 256, 64
    g3dCamera     m_camCur; // 260
    g3dVector     m_vCur; // 480, 120; 484, 121; 488, 122;
    g3dCamera     m_camComposite; // 492
    g3dCamera* m_pcamComposite; // 712, 89

    // vp coords
    float          m_fX0; // 720, 180
    float          m_fY0; // 724, 181
    float          m_fX1; // 728, 182
    float          m_fY1; // 732, 183

    g3dXForm      m_xEyeToWVec;  // 736, Eye to world; for Vectors only
    g3dXForm      m_xVpToEye;    // 800, Viewport to Eye
    g3dXForm      m_xEyeToW;     // 864, Eye to world; for Points only

    bool           m_bUsingRotationCenter; // 928
    g3dPoint      m_ptRotationCenter; // 932, 233; 936, 234; 940, 235; 944, 236

    int            m_nCompassMode; // 948, 237
    float          m_fCompassRotateDir; // 952, 238
    float          m_fCompassHeight; // 956, 239
    sesCPlaneEnum m_eCompassAxis; // 960, 240

    // Feedback
    g3dSketchPaletteEnum m_clrSketch;// 964, 241
    g3dColor      m_clrBase;// 968, 242; 972, 243; 976, 244; 980, 245
    g3dColor      m_clrHighlight;// 984, 246; 988, 247; 992, 248; 996, 249
    g3dSphere     m_spWcBall; // 1000, 250
    g3dSphere     m_spVpBall; // 1020, 255

    bool           m_bShowWCBall; // 1040
    bool           m_bShowVPBall; // 1041
    bool           m_bShowArc; // 1042
    bool           m_bShowZoom; // 1043
    bool           m_bShowPan; // 1044
    bool           m_bShowBox; // 1045

    bool           m_bZoomDragHorizontal;// 1046

    void  GenerateXForms();
    float MapVector(g3dVector&);

    ////////////////////////////
    // Hidden
    gruViewer(const gruViewer&);
    gruViewer& operator=(const gruViewer&);
    int operator==(const gruViewer&) const;
    int operator!=(const gruViewer&) const;
};

#endif  // #ifdef gruViewer_h