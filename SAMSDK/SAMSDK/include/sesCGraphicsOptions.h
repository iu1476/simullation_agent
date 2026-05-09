/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// sesCGraphicsOptions.h
// 
// Stores application wide graphics settings 


#ifndef sesCGraphicsOptions_h
#define sesCGraphicsOptions_h

//
// Includes
//

// begin local includes

#include <sesCCmdKeyword.h>
#include <sesCCanvasEnums.h>
#include <QString>

//
// Commands
//


#define  sesCGraphicsOptions_Kwd         "graphicsOptions"
#define  sesCDefaultGraphicsOptions_Kwd  "defaultGraphicsOptions"


//
// Command keywords
//

#define  sesCGraphicsDriver_Kwd        "graphicsDriver"

    // Settable options --------------
#define  sesCAutoFitAfterRotate_Kwd         "autoFitAfterRotate"
#define  sesCAutoFitDspGrps_Kwd             "_autoFitDisplayGroups"
#define  sesCBackgroundStyle_Kwd            "backgroundStyle"
#define  sesCBackgroundColor_Kwd            "backgroundColor"
#define  sesCBackgroundBottomColor_Kwd      "backgroundBottomColor"
#define  sesCBackgroundOverride_Kwd         "backgroundOverride"
#define  sesCBackingStore_Kwd               "backingStore"
#define  sesCDragMode_Kwd                   "dragMode"
#define  sesCHighlightMethod_Kwd            "highlightMethod"
#define  sesCHighlightMethodHint_Kwd        "highlightMethodHint"
#define  sesCMinFontSize_Kwd                "_minFontSize"
#define  sesCTranslucencyMode_Kwd           "translucencyMode"
#define  sesCTranslucencyStyle_Kwd          "_translucencyStyle"
#define  sesCTranslucencyLayers_Kwd         "_translucencyLayers"

    // OpenGL feature usage --------------
#define  sesCAntiAlias_Kwd                  "antiAlias"
#define  sesCAntiAliasMinWidth_Kwd          "_antiAliasMinWidth"
#define  sesCBackfaceCulling_Kwd            "backfaceCulling"
#define  sesCDisplayList_Kwd                "displayLists"
#define  sesCDoubleBuffering_Kwd            "doubleBuffering"
#define  sesCTextures_Kwd                   "textureMapping"
#define  sesCPrintTextures_Kwd              "printTextureMapping"
#define  sesCVertexArrays_Kwd               "vertexArrays"
#define  sesCVertexArraysInDLs_Kwd          "vertexArraysInDisplayLists"
#define  sesCswBackfaceCulling_Kwd          "_swBackfaceCulling"

    // OpenGL driver control --------------
#define  sesCDirectRendering_Kwd            "directRendering"
#define  sesCHardwareAcceleration_Kwd       "hardwareAcceleration"
#define  sesCHardwareOverlay_Kwd	     "hardwareOverlay"
#define  sesCHardwareOverlayAvailable_Kwd   "hardwareOverlayAvailable"
#define  sesCAccelerateOffScreen_Kwd        "accelerateOffScreen"
#define  sesCShadersAvailable_Kwd           "shadersAvailable"
#define  sesCVisualId_Kwd          	     "_visualId"
#define  sesCPrintVisualId_Kwd              "_printVisualId"

    // Tunable parameters ------------
#define  sesCPolygonOffsetConstant_Kwd      "polygonOffsetConstant"
#define  sesCPolygonOffsetSlope_Kwd         "polygonOffsetSlope"
#define  sesCPrintPolygonOffsetConstant_Kwd "printPolygonOffsetConstant"
#define  sesCPrintPolygonOffsetSlope_Kwd    "printPolygonOffsetSlope"
#define  sesCViewManipDLThreshold_Kwd       "viewManipDisplayListThreshold"

    // Limits - TBD - these labels have NOT been approved!!
#define  sesCViewportMaxWidth_Kwd           "viewportMaxWidth"
#define  sesCViepwortMaxHeight_Kwd          "viewportMaxHeight"
#define  sesCRasterMaxWidth_Kwd             "rasterMaxWidth"
#define  sesCRasterMaxHeight_Kwd            "rasterMaxHeight"
#define  sesCOffScreenWidth_Kwd             "offScreenWidth"
#define  sesCOffScreenHeight_Kwd            "offScreenHeight"

    // Private performace reporting
#define  sesCFramesPerSecond_Kwd            "_framesPerSecond"
#define  sesCMetricsOnScreen_Kwd            "_metricsOnScreen"
#define  sesCMetricsToStdout_Kwd            "_metricsToStdout"
#define  sesCPrimitivesPerFrame_Kwd         "_primitivesPerFrame"
#define  sesCPrimitivesPerSecond_Kwd        "_primitivesPerSecond"
#define  sesCSecondsPerFrame_Kwd            "_secondsPerFrame"


//
// Class definition
//

class sesCGraphicsOptions
{
public:
    sesCGraphicsOptions();

    sesCDriverEnm GetGraphicsDriverEnum() const { return m_eGraphicsDriver; }
    void SetGraphicsDriver(sesCDriverEnm eDriver) { m_eGraphicsDriver = eDriver; }

    bool GetAntiAlias() const { return m_bAntiAlias; }
    void SetAntiAlias(bool bAntiAlias) { m_bAntiAlias = bAntiAlias; }

    float GetAntiAliasMinWidth() const { return m_fAntiAliasMinWidth; }
    void  SetAntiAliasMinWidth(float fAntiAliasMinWidth) { m_fAntiAliasMinWidth = fAntiAliasMinWidth; }

    bool GetUseBackfaceCulling() const { return m_bUseBackfaceCulling; }
    void SetUseBackfaceCulling(bool bUseBackfaceCulling) { m_bUseBackfaceCulling = bUseBackfaceCulling; }

    bool GetUseSWBackfaceCulling() const { return m_bUseSWBackfaceCulling; }
    void SetUseSWBackfaceCulling(bool bUseSWBackfaceCulling) { m_bUseSWBackfaceCulling = bUseSWBackfaceCulling; }

    int  GetUserVisualId() const { return m_iVisualId; }
    void SetUserVisualId(int iVisualId) { m_iVisualId = iVisualId; }

    int  GetUserPrintVisualId() const { return m_iPrintVisualId; }
    void SetUserPrintVisualId(int iPrintVisualId) { m_iPrintVisualId = iPrintVisualId; }

    bool GetUseDisplayLists() const { return m_bUseDisplayLists; }
    void SetUseDisplayLists(bool bUseDisplayLists) { m_bUseDisplayLists = bUseDisplayLists; }

    bool GetUseTextures() const { return m_bUseTextures; }
    void SetUseTextures(bool bUseTextures) { m_bUseTextures = bUseTextures; }

    bool GetUsePrintTextures() const { return m_bUsePrintTextures; }
    void SetUsePrintTextures(bool bUsePrintTextures) { m_bUsePrintTextures = bUsePrintTextures; }

    bool GetUseDoubleBuffering() const { return m_bDoubleBuffering; }
    void SetUseDoubleBuffering(bool bDoubleBuffering) { m_bDoubleBuffering = bDoubleBuffering; }

    sesCDragModeEnm GetDrawingModeDuringVM() const { return m_eDrawingModeDuringVM; }
    void SetDrawingModeDuringVM(sesCDragModeEnm eDrawingModeDuringVM) { m_eDrawingModeDuringVM = eDrawingModeDuringVM; }

    int  GetTranslucencyMode() const { return m_nTranslucencyMode; }
    void SetTranslucencyMode(int nTranslucencyMode) { m_nTranslucencyMode = nTranslucencyMode; }

    int  GetTranslucencyStyle() const { return m_nTranslucencyStyle; }
    void SetTranslucencyStyle(int nTranslucencyStyle) { m_nTranslucencyStyle = nTranslucencyStyle; }

    int  GetTranslucencyLayers() const { return m_nTranslucencyLayers; }
    void SetTranslucencyLayers(int nTranslucencyLayers) { m_nTranslucencyLayers = nTranslucencyLayers; }

    bool GetAutoFitAfterRotate() const { return m_bAutofitAfterRotate; }
    void SetAutoFitAfterRotate(bool bAutofitAfterRotate) { m_bAutofitAfterRotate = bAutofitAfterRotate; }

    bool GetAutoFitDspGrps() const { return m_bAutofitDspGrps; }
    void SetAutoFitDspGrps(bool bAutofitDspGrps) { m_bAutofitDspGrps = bAutofitDspGrps; }

    sesCOverlayTypeEnum GetCurrentOverlayType() const { return m_eCurrOverlayType; }
    void SetCurrentOverlayType(sesCOverlayTypeEnum eOverlayType) { m_eCurrOverlayType = eOverlayType; }

    ushort GetCountPreferedOverlayTypes() const { return sizeof(m_ePreferedOverlayTypes) / sizeof(m_ePreferedOverlayTypes[0]); }
    sesCOverlayTypeEnum GetPreferedOverlayType(ushort uPreferenceIdx) const;
    void SetPreferedOverlayTypes(
        sesCOverlayTypeEnum eOverlayType_Choice1 = sesC_UndefinedOverlay,
        sesCOverlayTypeEnum eOverlayType_Choice2 = sesC_UndefinedOverlay,
        sesCOverlayTypeEnum eOverlayType_Choice3 = sesC_UndefinedOverlay,
        sesCOverlayTypeEnum eOverlayType_Choice4 = sesC_UndefinedOverlay
    );
    // Call this method to establish the prefered order of overlay types

    float GetPolygonOffsetConstant() const { return m_rPolygonOffsetConstant; }
    void SetPolygonOffsetConstant(float r) { m_rPolygonOffsetConstant = r; }

    float GetPolygonOffsetSlope() const { return m_rPolygonOffsetSlope; }
    void SetPolygonOffsetSlope(float r) { m_rPolygonOffsetSlope = r; }

    float GetPrintPolygonOffsetConstant() const { return m_rPrintPolygonOffsetConstant; }
    void SetPrintPolygonOffsetConstant(float r) { m_rPrintPolygonOffsetConstant = r; }

    float GetPrintPolygonOffsetSlope() const { return m_rPrintPolygonOffsetSlope; }
    void SetPrintPolygonOffsetSlope(float r) { m_rPrintPolygonOffsetSlope = r; }

    int  GetViewManipDLThreshold() const { return m_nViewManipDLThreshold; }
    void SetViewManipDLThreshold(int n) { m_nViewManipDLThreshold = n; }

    bool GetUseVertexArrays() const { return m_bUseVertexArrays; }
    void SetUseVertexArrays(bool b) { m_bUseVertexArrays = b; }

    bool GetUseVertexArraysInDLs() const { return m_bUseVertexArraysInDLs; }
    void SetUseVertexArraysInDLs(bool b) { m_bUseVertexArraysInDLs = b; }

    bool GetBackingStore() const { return m_bBackingStore; }
    void SetBackingStore(bool b) { m_bBackingStore = b; }

    bool GetDirectRendering() const { return m_bDirectRendering; }
    void SetDirectRendering(bool b) { m_bDirectRendering = b; }

    bool GetHardwareAcceleration() const { return m_bHardwareAcceleration; }
    void SetHardwareAcceleration(bool b) { m_bHardwareAcceleration = b; }

    bool GetAccelerateOffScreen() const { return m_bAccelerateOffScreen; }
    void SetAccelerateOffScreen(bool b) { m_bAccelerateOffScreen = b; }

    bool GetHardwareOverlayAvailable() const { return m_bHardwareOverlayAvailable; }
    void SetHardwareOverlayAvailable(bool b) {
        m_bHardwareOverlayAvailable = b;
        if (!b) m_bHardwareOverlay = false;
    }

    bool GetShadersAvailable() const { return m_bShadersAvailable; }
    void SetShadersAvailable(bool b) { m_bShadersAvailable = b; }

    bool GetHardwareOverlay() const { return m_bHardwareOverlay; }
    void SetHardwareOverlay(bool b) { m_bHardwareOverlay = b; }

    sesCViewBackgroundStyleEnm GetBackgroundStyle() const
    {
        return m_eBackgroundStyle;
    }
    void SetBackgroundStyle(sesCViewBackgroundStyleEnm eBackgroundStyle)
    {
        m_eBackgroundStyle = eBackgroundStyle;
    }

    QString GetBackgroundColor() const { return m_sBackgroundColor; }
    void SetBackgroundColor(QString& sBackgroundColor)
    {
        m_sBackgroundColor = sBackgroundColor;
    }

    QString GetBackgroundBottomColor() const { return m_sBackgroundBottomColor; }
    void SetBackgroundBottomColor(QString& sBackgroundBottomColor) { m_sBackgroundBottomColor = sBackgroundBottomColor; }

    bool GetBackgroundOverride() const { return m_bBackgroundOverride; }
    void SetBackgroundOverride(bool b) { m_bBackgroundOverride = b; }

    int  GetViewportMaxWidth() const { return  m_nViewportMaxWidth; }
    void SetViewportMaxWidth(int w) { m_nViewportMaxWidth = w; }
    int  GetViewportMaxHeight() const { return m_nViewportMaxHeight; }
    void SetViewportMaxHeight(int h) { m_nViewportMaxHeight = h; }
    int  GetRasterMaxWidth() const { return m_bAccelerateOffScreen ? m_nOffScreenWidth : m_nRasterMaxWidth; }
    void SetRasterMaxWidth(int w) { m_nRasterMaxWidth = w; }
    int  GetRasterMaxHeight() const { return m_bAccelerateOffScreen ? m_nOffScreenHeight : m_nRasterMaxHeight; }
    void SetRasterMaxHeight(int h) { m_nRasterMaxHeight = h; }
    void SetOffScreenWidth(int w) { m_nOffScreenWidth = w; }
    void SetOffScreenHeight(int h) { m_nOffScreenHeight = h; }
    float GetMinFontSize() const { return m_rMinFontSize; }
    void  SetMinFontSize(float r) { m_rMinFontSize = r; }

    // Private performace reporting
    bool GetShowFramesPerSecond() const { return m_bFramesPerSecond; }
    void SetShowFramesPerSecond(bool b) { m_bFramesPerSecond = b; }
    bool GetShowMetricsOnScreen() const { return m_bMetricsOnScreen; }
    void SetShowMetricsOnScreen(bool b) { m_bMetricsOnScreen = b; }
    bool GetShowMetricsToStdout() const { return m_bMetricsToStdout; }
    void SetShowMetricsToStdout(bool b) { m_bMetricsToStdout = b; }
    bool GetShowPrimitivesPerFrame() const { return m_bPrimitivesPerFrame; }
    void SetShowPrimitivesPerFrame(bool b) { m_bPrimitivesPerFrame = b; }
    bool GetShowPrimitivesPerSecond() const { return m_bPrimitivesPerSecond; }
    void SetShowPrimitivesPerSecond(bool b) { m_bPrimitivesPerSecond = b; }
    bool GetShowSecondsPerFrame() const { return m_bSecondsPerFrame; }
    void SetShowSecondsPerFrame(bool b) { m_bSecondsPerFrame = b; }

    const sesCGraphicsOptions& operator=(const sesCGraphicsOptions&);

    bool operator==(const sesCGraphicsOptions&) const;
    bool operator!=(const sesCGraphicsOptions&) const;

private:

    sesCDriverEnm  m_eGraphicsDriver; // 0, 0
    // see enum declaration on sesCCanvasEnums.h
    // This variable should never be sesCNullDriver

// Settable options --------------

    sesCOverlayTypeEnum m_ePreferedOverlayTypes[4]; //4,1;8,2;12,3;16,4
    // Prefered algorithms used to draw on the overlay plane
    sesCOverlayTypeEnum m_eCurrOverlayType;// 20, 5
    // Current algorithm used to draw on the overlay plane
    // (usually this plane is used to draw highlights)
    // Records the type of overlays being used:
    // . not yet allocated
    // . hardware overlays (best if available)
    // . overlay emulations through back buffer (fails in 
    //   some graphics cards)
    // . overlay emulation through XOR + OpenGL display 
    //   lists (has color artifacts)
    // . overlay emulation through blending + OpenGL  
    //   display lists (no distinct colors on the overlay
    //   plane)
    sesCDragModeEnm m_eDrawingModeDuringVM;// 24, 6
    // Drawing mode during view manipulations

    int m_nTranslucencyMode;// 28, 7
    // Translucency mode
    int m_nTranslucencyStyle;// 32, 8
    // Translucency style - hidden (use TranslucencyMode)
        // . negative - calculated from m_nTranslucencyMode
        // . 1 - pass-through, no special handling
        // . 2 - defer
        // . 3 - weighted average    (if m_bShadersAvailable is True)
        // . 4 - dual depth peeling  (if m_bShadersAvailable is True)
        // . 5 - depth peeling       (if m_bShadersAvailable is True)
        // . 6 - manual sort
    int m_nTranslucencyLayers;// 36, 9
    // Translucency layers - hidden (use TranslucencyMode)
        // Only used if Translucency Style is [dual] depth peeling
        // . 0 - query: keep going until done
        // . n - (positive) number of layers

    sesCViewBackgroundStyleEnm m_eBackgroundStyle;// 40, 10
    // Background style (solid or gradient) for viewport windows.
    QString m_sBackgroundColor; // 48
    // Background color for viewport windows.
    QString m_sBackgroundBottomColor; // 64
    // Bottom background color for viewport windows.
    bool m_bBackgroundOverride; // 80, 80
    // Allow scene to override gradient background with solid color.
    bool m_bAutofitAfterRotate; // 81
    // if true, autofit is invoked after rotations.
    bool m_bAutofitDspGrps; // 82
    // if true, autofit is invoked after change in display groups.
    bool m_bBackingStore; // 83
    // if true, use backing store for viewports
    // OpenGL feature usage --------------

    bool  m_bAntiAlias; // 84
    float m_fAntiAliasMinWidth; // 88, 22,Minimum pixel line width for anti-aliased lines

    bool m_bUseBackfaceCulling; // 92
    // If true (default), the OpenGL driver honors requests to enable backface culling.
    // Otherwise culling will be disabled and performance will suffer.
    bool m_bUseSWBackfaceCulling;// 93, software backface culling

    int m_iVisualId; 		// 96, 24, Visual id
    int m_iPrintVisualId; 	// 100, 25, Print Visual id

    bool m_bUseDisplayLists; // 104
    // if true display lists are used (if available)
    bool m_bDoubleBuffering; // 105
    // if true, rendering is performed to the back buffer and 
    // then copied to the front buffer (or better, the buffers are
    // swapped)
    // This smoothes scene transitions (drawing is done on a non visible 
    // buffer, and flipping the buffers is an immediate operation).
    // If false, graphics are rendered into the front buffer
    // (this may be either the only choice on some machines, or the 
    // user's choice).
    bool m_bUseTextures; // 106
    // The value of this flag is passed back to the module/vis/ker/impl facility.
// It uses this setting to control if contours will be drawn using textures.
    bool m_bUsePrintTextures; // 107
    // The value of this flag, instead of m_bUseTextures, is passed back to the
// module/vis/ker/impl facility when the renderer is printing.
    bool m_bUseVertexArrays; // 108
    // If true (default), the OpenGL driver uses vertex arrays. Otherwise it will
    // walk vertex arrays internally and call all the necessary OpenGL primitives.
    bool m_bUseVertexArraysInDLs; // 109
    // If true (default), the OpenGL driver allows the use of vertex arrays, if
// enabled, when building a display list. Otherwise it will disable vertex
    // arrays whenever it is building a display list.

    // OpenGL driver control --------------
    bool m_bDirectRendering; // 110
    // If true, the OpenGL driver tries to use direct rendering.
    // Can only be changed at startup time
    bool m_bHardwareAcceleration; // 111
    // On native NT it is possible to request the software OpenGL driver
    // delivered with the OS be used instead of the hardware OpenGL driver
    // delivered with the graphics card.
    bool m_bAccelerateOffScreen; // 112
    // If true, allow use of OpenGL PBuffers for off-screen rendering.
    bool m_bHardwareOverlayAvailable; // 113
    // If true, the application and system support hardware overlay.
    bool m_bShadersAvailable; // 114
    // If true, the application and system support GLSL vertex and pixel shaders.
    bool m_bHardwareOverlay; // 115
    // If false, do NOT provide support for hardware overlay.

    // Tunable parameters ------------

    float m_rPolygonOffsetConstant; // 116, 29
    float m_rPolygonOffsetSlope; // 120, 30
    // Polygon Offset values (used when displaying to the terminal)
    float m_rPrintPolygonOffsetConstant; // 124, 31
    float m_rPrintPolygonOffsetSlope; // 128, 32
    // Polygon Offset values (used when printing or creating a raster file)
    int   m_nViewManipDLThreshold; // 132, 33
    // If the number of primitives in the previous display did not exceed 
    // this value, then it will be possible for a scene to request a display 
    // list be built for the duration of a dynamics (view manipulation) update.
    // This value is 100000x the number used in the Python interface.

    float m_rMinFontSize; // 136, 34
    float m_rMaxFontSize; // 140, 35

    int m_nViewportMaxWidth;	// 144, 36, Viewport width/height
    int m_nViewportMaxHeight; // 148, 37
    int m_nRasterMaxWidth;	// 152, 38, unaccelerated width/height
    int m_nRasterMaxHeight; // 156, 39
    int m_nOffScreenWidth;      // 160, 40, accelerated width/height
    int m_nOffScreenHeight; // 164, 41

    // Private performace reporting ------------

    bool m_bFramesPerSecond; // 168
    bool m_bMetricsOnScreen; // 169
    bool m_bMetricsToStdout; // 170
    bool m_bPrimitivesPerFrame; // 171
    bool m_bPrimitivesPerSecond; // 172
    bool m_bSecondsPerFrame; // 173

};


////////////////////////////////////////////////////////////
// inlines

inline
const sesCGraphicsOptions&
sesCGraphicsOptions::operator=(const sesCGraphicsOptions& other)
{
    if (&other == this)
        return *this;

    m_eGraphicsDriver = other.m_eGraphicsDriver;
    m_bAntiAlias = other.m_bAntiAlias;
    m_fAntiAliasMinWidth = other.m_fAntiAliasMinWidth;
    m_bUseBackfaceCulling = other.m_bUseBackfaceCulling;
    m_bUseSWBackfaceCulling = other.m_bUseSWBackfaceCulling;
    m_bUseDisplayLists = other.m_bUseDisplayLists;
    m_bUseTextures = other.m_bUseTextures;
    m_bUsePrintTextures = other.m_bUsePrintTextures;
    m_bDoubleBuffering = other.m_bDoubleBuffering;
    m_ePreferedOverlayTypes[0] = other.m_ePreferedOverlayTypes[0];
    m_ePreferedOverlayTypes[1] = other.m_ePreferedOverlayTypes[1];
    m_ePreferedOverlayTypes[2] = other.m_ePreferedOverlayTypes[2];
    m_ePreferedOverlayTypes[3] = other.m_ePreferedOverlayTypes[3];
    m_eCurrOverlayType = other.m_eCurrOverlayType;
    m_bBackingStore = other.m_bBackingStore;
    m_eDrawingModeDuringVM = other.m_eDrawingModeDuringVM;
    m_nTranslucencyMode = other.m_nTranslucencyMode;
    m_nTranslucencyStyle = other.m_nTranslucencyStyle;
    m_nTranslucencyLayers = other.m_nTranslucencyLayers;
    m_bAutofitAfterRotate = other.m_bAutofitAfterRotate;
    m_bAutofitDspGrps = other.m_bAutofitDspGrps;
    m_rPolygonOffsetConstant = other.m_rPolygonOffsetConstant;
    m_rPolygonOffsetSlope = other.m_rPolygonOffsetSlope;
    m_rPrintPolygonOffsetConstant = other.m_rPrintPolygonOffsetConstant;
    m_rPrintPolygonOffsetSlope = other.m_rPrintPolygonOffsetSlope;
    m_nViewManipDLThreshold = other.m_nViewManipDLThreshold;
    m_bUseVertexArrays = other.m_bUseVertexArrays;
    m_bUseVertexArraysInDLs = other.m_bUseVertexArraysInDLs;
    m_bDirectRendering = other.m_bDirectRendering;
    m_bHardwareAcceleration = other.m_bHardwareAcceleration;
    m_bAccelerateOffScreen = other.m_bAccelerateOffScreen;
    m_bHardwareOverlayAvailable = other.m_bHardwareOverlayAvailable;
    m_bShadersAvailable = other.m_bShadersAvailable;
    m_bHardwareOverlay = other.m_bHardwareOverlay;
    m_eBackgroundStyle = other.m_eBackgroundStyle;
    m_sBackgroundColor = other.m_sBackgroundColor;
    m_sBackgroundBottomColor = other.m_sBackgroundBottomColor;
    m_bBackgroundOverride = other.m_bBackgroundOverride;
    m_nViewportMaxWidth = other.m_nViewportMaxWidth;
    m_nViewportMaxHeight = other.m_nViewportMaxHeight;
    m_nRasterMaxWidth = other.m_nRasterMaxWidth;
    m_nRasterMaxHeight = other.m_nRasterMaxHeight;
    m_nOffScreenWidth = other.m_nOffScreenWidth;
    m_nOffScreenHeight = other.m_nOffScreenHeight;

    m_rMinFontSize = other.m_rMinFontSize;
    m_rMaxFontSize = other.m_rMaxFontSize;

    m_bFramesPerSecond = other.m_bFramesPerSecond;
    m_bMetricsOnScreen = other.m_bMetricsOnScreen;
    m_bMetricsToStdout = other.m_bMetricsToStdout;
    m_bPrimitivesPerFrame = other.m_bPrimitivesPerFrame;
    m_bPrimitivesPerSecond = other.m_bPrimitivesPerSecond;
    m_bSecondsPerFrame = other.m_bSecondsPerFrame;
    m_iVisualId = other.m_iVisualId;
    m_iPrintVisualId = other.m_iPrintVisualId;
    return *this;
}


inline
bool
sesCGraphicsOptions::operator==(const sesCGraphicsOptions& other) const
{
    return  m_eGraphicsDriver == other.m_eGraphicsDriver &&
        m_bAntiAlias == other.m_bAntiAlias &&
        m_fAntiAliasMinWidth == other.m_fAntiAliasMinWidth &&
        m_bUseBackfaceCulling == other.m_bUseBackfaceCulling &&
        m_bUseSWBackfaceCulling == other.m_bUseSWBackfaceCulling &&
        m_bUseDisplayLists == other.m_bUseDisplayLists &&
        m_bUseTextures == other.m_bUseTextures &&
        m_bUsePrintTextures == other.m_bUsePrintTextures &&
        m_bDoubleBuffering == other.m_bDoubleBuffering &&
        m_ePreferedOverlayTypes[0] == other.m_ePreferedOverlayTypes[0] &&
        m_ePreferedOverlayTypes[1] == other.m_ePreferedOverlayTypes[1] &&
        m_ePreferedOverlayTypes[2] == other.m_ePreferedOverlayTypes[2] &&
        m_ePreferedOverlayTypes[3] == other.m_ePreferedOverlayTypes[3] &&
        m_eCurrOverlayType == other.m_eCurrOverlayType &&
        m_bBackingStore == other.m_bBackingStore &&
        m_eDrawingModeDuringVM == other.m_eDrawingModeDuringVM &&
        m_nTranslucencyMode == other.m_nTranslucencyMode &&
        m_nTranslucencyStyle == other.m_nTranslucencyStyle &&
        m_nTranslucencyLayers == other.m_nTranslucencyLayers &&
        m_bAutofitAfterRotate == other.m_bAutofitAfterRotate &&
        m_bAutofitDspGrps == other.m_bAutofitDspGrps &&
        m_rPolygonOffsetConstant == other.m_rPolygonOffsetConstant &&
        m_rMinFontSize == other.m_rMinFontSize &&
        m_rMaxFontSize == other.m_rMaxFontSize &&
        m_rPolygonOffsetSlope == other.m_rPolygonOffsetSlope &&
        m_rPrintPolygonOffsetConstant == other.m_rPrintPolygonOffsetConstant &&
        m_rPrintPolygonOffsetSlope == other.m_rPrintPolygonOffsetSlope &&
        m_nViewManipDLThreshold == other.m_nViewManipDLThreshold &&
        m_bUseVertexArrays == other.m_bUseVertexArrays &&
        m_bUseVertexArraysInDLs == other.m_bUseVertexArraysInDLs &&
        m_bDirectRendering == other.m_bDirectRendering &&
        m_bHardwareAcceleration == other.m_bHardwareAcceleration &&
        m_bAccelerateOffScreen == other.m_bAccelerateOffScreen &&
        m_bHardwareOverlayAvailable == other.m_bHardwareOverlayAvailable &&
        m_bShadersAvailable == other.m_bShadersAvailable &&
        m_bHardwareOverlay == other.m_bHardwareOverlay &&
        m_eBackgroundStyle == other.m_eBackgroundStyle &&
        m_sBackgroundColor == other.m_sBackgroundColor &&
        m_sBackgroundBottomColor == other.m_sBackgroundBottomColor &&
        m_bBackgroundOverride == other.m_bBackgroundOverride &&
        m_nViewportMaxWidth == other.m_nViewportMaxWidth &&
        m_nViewportMaxHeight == other.m_nViewportMaxHeight &&
        m_nRasterMaxWidth == other.m_nRasterMaxWidth &&
        m_nRasterMaxHeight == other.m_nRasterMaxHeight &&
        m_nOffScreenWidth == other.m_nOffScreenWidth &&
        m_nOffScreenHeight == other.m_nOffScreenHeight &&
        m_iVisualId == other.m_iVisualId &&
        m_iPrintVisualId == other.m_iPrintVisualId;
}


inline bool sesCGraphicsOptions::operator!=(const sesCGraphicsOptions& rhs) const
{
    return !(*this == rhs);
}


#endif  // #ifdef sesCGraphicsOptions_h