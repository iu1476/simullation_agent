/* -*- mode: c++ -*- */
#ifndef fmdGLXGlyphServer_h
#define fmdGLXGlyphServer_h

//
// Includes
//

//
// Begin local includes
//
#include <oglUtils.h>
#include <oglGlyphServer.h>
#include <g3dTypes.h>
#include <g3dBitmap.h>
//
// Forward declarations
//

class fmdDLFont;
class fspFontServer;
class g3dColor;
class graFeedbackHandler;

//
// Work around a Hummingbird bug when displaying to Windows 9x,NT
//
#define ADJUST_HUMMINGBIRD_TEXT		0

//
// Class definition
//

class fmdGLXGlyphServer : public oglGlyphServer
{
public:

    fmdGLXGlyphServer(
        float xres,
        float yres);
    ~fmdGLXGlyphServer();

    void SetXRes(float xres) { m_rPixelsPerMM_X = xres; }
    void SetYRes(float yres) { m_rPixelsPerMM_Y = yres; }
    void SetScaleX(float scaleX) { m_rScale_X = scaleX; }
    void SetScaleY(float scaleY) { m_rScale_Y = scaleY; }

    float GetXRes() const { return m_rPixelsPerMM_X; }
    float GetYRes() const { return m_rPixelsPerMM_Y; }
    float GetScaleX() const { return m_rScale_X; }
    float GetScaleY() const { return m_rScale_Y; }

    float GetWidth(const QString&);
    float GetWidth(const g3dMarker&);
    float GetHeight(const QString&, float* descent);
    float GetHeight(const g3dMarker&);

    float GetMarkerPixelSize() { return m_fRequestedMarkerSize; }

    void TextFont(const QString&);
    void UnloadXFont(uint uFontID);

    void PrecisionText(bool b) { m_bPrecisionText = b; }
    void PrecisionHardcopyText(bool b) { m_bPrecisionHardcopyText = b; }
    // Used to force precision text computations during
    // hardcopy generation via GL
    void MarkerSize(float sizeMM, int minPixels);

    void String(const QString&, const g3dPoint&, gdrPositionEnum pos, bool);
    void Strings(const QString*, const g3dPoint*, int, gdrPositionEnum pos);
    void Marker(const g3dMarker&, const g3dPoint&, gdrPositionEnum pos);
    void Markers(const g3dMarker&, const g3dListPoint&,
        int   nStart, int   nCount, gdrPositionEnum pos);

    void CreatePendingDisplayLists();
    void DumpContextDisplayLists();
    // Called  by the client code for each context just before
    // destroying the object

// Feedback and suppression control
    void SupressOutput(bool b) { m_bSupressOutput = b; }
    // Used to ignore text rendering requests during
    // hardcopy generation via GL. This allows us to
    // Overlay the text using postscript directly.

    void BeginFeedbackMode(graFeedbackHandler*, bool);
    void EndFeedbackMode() { m_bInFeedbackMode = false; }
    void ResetFeedbackBuffer();
    void FlushFeedbackBuffer();
    // Feedback routines. used to support hardcopy
        // requirements

protected:
    graFeedbackHandler* m_handler; // 8, 1
private:
    fspFontServer& FontServer() const { return m_fspFontServer; }
    void CreateFontDisplayLists(uint uFontID);
    uint CreateMarkersDisplayLists();
    // Create display lists for all the marker types at the requested 
    // size on the current context (or on a context that shares display 
    // lists with the current one)
    // returns the id of the first display list for the cached markers
        // or zero if it was unable to define the intended display lists
    void SetMruMarker(g3dMarkerEnum eMarkerType);
    // Sets the bitmap with the Most Recently Used marker. 
    // This bitmap is used when it is not possible to cache the markers
    // on display lists.

    bool AreDisplayListsShared(const QOpenGLContext* glxctx_A, const QOpenGLContext* glxctx_B) const;
    // returns true if the display lists between the two contexts are
    // shared; false otherwise
    void DrawString(const QString& str, bool);
    // Draw a string using display lists if available or bitmaps otherwise
    void DrawSmoothString(const QString& str, bool);
    // Draw a smooth string using display lists if available or bitmaps otherwise
    float GetCurrentFontHeight();

    fspFontServer& m_fspFontServer; // 16, 2
    float  m_rPixelsPerMM_X; // 24, 6
    float  m_rPixelsPerMM_Y; // 28, 7
    float  m_rScale_X; // 32, 8
    float  m_rScale_Y; // 36, 9

    ////////////////////////
    // Loaded Fonts
    struct fmdGLXFont
    {
        fmdGLXFont(QOpenGLContext* glxctx, uint uFontId);
        ~fmdGLXFont();

        const QOpenGLContext* m_glxctx; // 0, 0
        const uint m_uFontId; // 8, 2
        fmdDLFont* m_dlfont; // 16, 2
    };

    fmdGLXFont* m_apGlxFont[256]; // 40, 5
    int         m_nCurrFontIdx; // 2088, 522
    int         m_nFontCount; // 2092, 523
    // Font cache
    // Fonts are identified by font id AND
    // compatible contexts
    uint  m_uCurrFontId; // 2096, 524
    // Id of the current font. Available even if there is no corresponding
    // entry in m_apGlxFont
    float m_fCurrFontHeight;  // 2100, 525 Height of the current font (as height of "Gg1")

    ////////////////////////
    // Precision text
    bool m_bPrecisionText; // 2104
    bool m_bPrecisionHardcopyText; // 2105

    ////////////////////////
    // Markers
    struct fmdGLXMarker
    {
        fmdGLXMarker();

        QOpenGLContext* m_glxctx;
        // NULL for invalid entries
        // Current context at the time markers were created
        int	m_nMarkersSizePixels;
        // The size (in pixels) of the markers drawn by the 
        // display lists
        uint m_uFirstMarkerDisplayListId;
        // Start of display lists to hold markers
    };

    fmdGLXMarker  m_glxMarkerCache[8]; // 2112, 264
    // We cache markers per set of contexts that share display lists
    fmdGLXMarker* m_pCurrentContextMarkerCache; // 2240, 280
    // Pointer to the entry on the previous array that contains
    // a marker cache for the current GLXContext. NULL if no entry 
    // has a marker cache valid for the current context.


    float m_fRequestedMarkerSize; // 2248, 562
    int   m_nRequestedMarkerSize; // 2252, 563
    // Last requested size. We store this until we need
    // to build the marker cache. 

    g3dBitmap	    m_bitmapMruMarker; // 2256
    int	            m_nMruMarkerSize; // 2304, 576
    g3dMarkerEnum  m_eMruMarkerType; // 2308, 577
    // If we were not able to cache the Most Recently Used (MRU)
    // marker on the cache with display lists, then we cache
    // it in these variables
    
    ////////////////////////
    // SupressOutput - used for supporting use of postscript fonts
    // during hardcopy generation
    bool m_bSupressOutput; // 2312

    //////////////////////
    // an auxiliary data structure used to hold the attribute data for
    // graphics entities that are feedback to the controlling object
    // A tagged union is used to keep this representation
    // compact. However, care must be taken in memory management - 
    // in particular we must be careful about destructor calls on members
    // of the union - therefore a pointer to QString is used to provide
    // more explicit control.
    struct FeedbackAttribute
    {
        // NOTE: currently only textFont and stringAttr is used.
        // It may be desireable to also handle marker data as well
        enum
        {
            markerSizeAttr,
            precisionTextAttr,
            textFontAttr,
            stringAttr,
            markerAttr
        } tag;
        union
        {
            struct { float sizeMM; int minPixels; } markerSize;
            bool precisionText;
            QString* textFont;
            struct { QString* s; g3dPoint* p; g3dColor* c; } string;
            struct { g3dMarker* m; g3dPoint* p; g3dColor* c; } marker;
        } u;
        struct FeedbackAttribute* next;
    };

    // utilities to manage the feedback attribute list
    FeedbackAttribute* PopFeedbackAttribute();
    void AppendFeedbackAttribute(FeedbackAttribute*);
    void DeleteFeedbackAttribute(FeedbackAttribute*);

    // the head and tail of the attribute list
    FeedbackAttribute* m_pFeedbackAttributeHead; // 2320, 290
    FeedbackAttribute* m_pFeedbackAttributeTail; // 2328, 291

    // the feedback mode flag
    bool m_bInFeedbackMode; // 2336


    ////////////////////////
    // Hidden
    fmdGLXGlyphServer(const fmdGLXGlyphServer&);
    fmdGLXGlyphServer& operator=(const fmdGLXGlyphServer&);
    int operator==(const fmdGLXGlyphServer&) const;
    int operator!=(const fmdGLXGlyphServer&) const;
};

////////////////////////////////////////////////////////////
// inlines

inline fmdGLXGlyphServer::fmdGLXFont::fmdGLXFont(QOpenGLContext* glxctx, uint uFontId)
    :   m_glxctx(glxctx), m_uFontId(uFontId), m_dlfont(NULL)
{

}


inline fmdGLXGlyphServer::fmdGLXMarker::fmdGLXMarker() 
    :   m_glxctx(0), m_uFirstMarkerDisplayListId(0),m_nMarkersSizePixels(0)
{

}

#endif  // #ifdef fmdGLXGlyphServer_h
