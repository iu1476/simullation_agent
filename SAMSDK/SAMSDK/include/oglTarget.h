/* -*- mode: c++ -*- */
#ifndef oglTarget_h
#define oglTarget_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes
#include <g3dTypes.h>
#include <g3dColor.h>
#include <g3dCamera.h>
#include <sesCCanvasEnums.h>

//
// Forward declarations
//

class g3dPoint;
class g3dVector;
class g3dRay;
class g3dXForm;

//
// Class definition
//


class oglTarget
{
public:

    oglTarget();
    oglTarget(float pixelsPerMM_X,
        float pixelsPerMM_Y,
        float nominalPointSize,
        float nominalLineSize);
    ~oglTarget() {}

    void SetOrigin(float x, float y) { m_xmin = x; m_ymin = y; }
    void SetWidth(float w) { m_width = w; }
    void SetHeight(float h) { m_height = h; }
    void SetXRes(float xres) { m_pixelsPerMM_X = xres; }
    void SetYRes(float yres) { m_pixelsPerMM_Y = yres; }
    void SetScaleX(float scaleX) { m_scale_X = scaleX; }
    void SetScaleY(float scaleY) { m_scale_Y = scaleY; }

    float GetXMin() const { return m_xmin; }
    float GetYMin() const { return m_ymin; }
    float GetWidth() const { return m_width; }
    float GetHeight() const { return m_height; }
    float GetXRes() const { return m_pixelsPerMM_X; }
    float GetYRes() const { return m_pixelsPerMM_Y; }
    float GetScaleX() const { return m_scale_X; }
    float GetScaleY() const { return m_scale_Y; }

    void SetCamera(const g3dCamera&, const g3dPoint* pMin = NULL, const g3dPoint* pMax = NULL);
    void SetFGColor(const g3dColor& c) { m_fg = c; }
    void SetBGColor(const g3dColor& c) { m_bg = m_bgTop = m_bgBottom = c; m_bRampBg = false; }
    void SetBGColor(const g3dColor& c, const g3dColor& c2);
    void SetTilePercentages(
        float xminPercent = 0.0f,
        float yminPercent = 0.0f,
        float xmaxPercent = 1.0f,
        float ymaxPercent = 1.0f);

    const g3dPoint GetViewportPos(const g3dPoint&) const;
    const g3dRay& GetWCRay(const g3dPoint&) const;
    const g3dCamera& GetCamera() const { return m_camera; }
    const g3dColor& GetFGColor() const { return m_fg; }
    const g3dColor& GetBGColor() const { return m_bg; }
    const g3dColor& GetBGTopColor() const { return m_bgTop; }
    const g3dColor& GetBGBottomColor() const { return m_bgBottom; }
    bool GetBGRamp() const { return m_bRampBg; }

    void PointSize(float pointDiameterMM = 0.f);
    void LineSize(float lineWidthMM = 0.f, float minLineWidthPix = 1.f);
    void LineStyle(g3dLineStyleEnum);

    float GetPointSize()             const { return m_fPointDiameterMM; }
    float GetLineSize()             const { return m_fLineWidthMM; }
    g3dLineStyleEnum GetLineStyle() const { return m_eLineStyle; }

    ///////////////////////////////////////////////////
    // print and selection specific interface


    int   GetViewportWidthPixels() const { /*TODO*/ return (int)(m_width * m_pixelsPerMM_X); }
    int   GetViewportHeightPixels() const { /*TODO*/ return (int)(m_height * m_pixelsPerMM_Y); }
    float GetViewportWidthMM() const { /*TODO*/ return m_width; }
    float GetViewportHeightMM() const { /*TODO*/ return m_height; }

    int   GetViewportXMinPixels() const { return (int)(m_xmin * m_pixelsPerMM_X); }
    int   GetViewportXMaxPixels() const { return ((int)((m_xmin + m_width) * m_pixelsPerMM_X)) - 1; }
    int   GetViewportYMinPixels() const { return (int)(m_ymin * m_pixelsPerMM_Y); }
    int   GetViewportYMaxPixels() const { return ((int)((m_ymin + m_height) * m_pixelsPerMM_Y)) - 1; }
    // Return the first and last pixels contained within the current
    // viewport in each direction. Note that these are image
        // coordinates, which may be outside the current tile
    float GetViewportXMinMM() const { return m_xmin; }
    float GetViewportXMaxMM() const { return m_xmin + m_width; }
    float GetViewportYMinMM() const { return m_ymin; }
    float GetViewportYMaxMM() const { return m_ymin + m_height; }
    // Return the first and last MM contained within the current
    // viewport in each direction. Note that these are image
        // coordinates, which may be outside the current tile

    int   GetTileViewport_WidthPixels() const { /*TODO*/ return GetViewportWidthPixels(); }
    int   GetTileViewport_HeightPixels() const { /*TODO*/ return GetViewportHeightPixels(); }

    int   GetTileViewport_XMinPixels() const { /*TODO*/ return GetViewportXMinPixels(); }
    int   GetTileViewport_YMinPixels() const { /*TODO*/ return GetViewportYMinPixels(); }
    int   GetTileViewport_XMaxPixels() const { /*TODO*/ return GetViewportXMaxPixels(); }
    int   GetTileViewport_YMaxPixels() const { /*TODO*/ return GetViewportYMaxPixels(); }

    enum YAxisDirectionEnum { upwards, downwards };

    YAxisDirectionEnum GetViewportYAxisDirection() const { /*TODO*/ return upwards; }
    void SetViewportYAxisDirection(YAxisDirectionEnum enmYAxisDirection) { /*TODO*/ }

    // end - print and selection specific interface
    ///////////////////////////////////////////////////


private:

    float       m_pixelsPerMM_X; // 0, 0
    float       m_pixelsPerMM_Y; // 4, 1
    float       m_pointDiameterPixels_Default; // 8, 2
    float       m_lineWidthPixels_Default; // 12, 3
    float       m_scale_X; // 16, 4
    float       m_scale_Y; // 20, 5

    float       m_xmin; // 24, 6
    float       m_ymin; // 28, 7
    float       m_width; // 32, 8
    float       m_height; // 36, 9
    g3dCamera  m_camera; // 40
    g3dColor   m_fg; // 260, 65
    g3dColor   m_bg; // 276, 69
    g3dColor   m_bgTop; // 292, 73
    g3dColor   m_bgBottom; // 308, 77
    bool        m_bRampBg; // 324

    float	m_fPointDiameterMM; // 328, 82
    float	m_fLineWidthMM; // 332, 83
    g3dLineStyleEnum m_eLineStyle; // 336, 84

    float       m_xminTilePercent; // 340, 85
    float       m_yminTilePercent; // 344, 86
    float       m_xmaxTilePercent; // 348, 87
    float       m_ymaxTilePercent; // 352, 88

    g3dXForm   m_xVPToEye; // 356
    g3dXForm   m_xVomInv; // 420

    ////////////////////
    // Hidden
    int operator==(const oglTarget&) const;
    int operator!=(const oglTarget&) const;
};

#endif  // #ifdef oglTarget_h