#ifndef fmdViewport_h
#define fmdViewport_h
//
// Begin Local Includes
//
#include <g3dColor.h>
#include <fmdGLDC.h>

#include <omuPrimTuple.h>
class fmdContext;
class fmdViewport;
class QStackedWidget;
class sw_Plot2dInterface;

typedef fmdGLDC BaseWindow;
typedef QWindow* ParentWindow;

class fmdWin : public BaseWindow
{
    Q_OBJECT
public:
    fmdWin(
        fmdContext* pContext, 
        fmdViewport* pVP, 
        QWindow* parent, 
        fmdGLContext* sctx,
        int x = 0, int y = 0, 
        int w = 0, int h = 0
    );
    virtual ~fmdWin();

    void SetKerWindow(bool bState) { m_bKerWindow = bState; }
    void SetDimensionsMM(float r32Width, float r32Height);

protected:
    virtual void paintGL() override;
    virtual void resizeGL(int w, int h) override;

public:
    // Defaults to window receiving message
    int drawBackingStore(QRect* rect = 0);
    bool haveBackingStore() { return m_bValidBS; }
    bool wantBackingStore();
private:
    bool m_bKerWindow; // 264
    fmdContext* m_pContext; // 272, 34
    fmdViewport* m_pVP; // 280, 35
    bool m_bResize; // 288
    bool m_bValidBS; // 289
    //QBackingStore
    //QOpenGLTexture* m_pTexture; // 296, 37 Texture to hold backing store data
public:
    double m_dPrevDispTime; // 304, 38
    double m_dPrevBsTime; // 312, 39
};

typedef fmdWin* fmdWindow;

////////////////////////////////////////
// fmdViewport
//

class fmdViewport : public QObject
{
    Q_OBJECT
public:
    fmdViewport(int i32Id, ParentWindow wndParent);
    ~fmdViewport();

    int	GetId() const { return m_knId; }
    ParentWindow GetParentWindow() const { return m_kwndParent; }

    void SetDimensionsMM(float r32Width, float r32Height);
    float GetWidthMM() const { return m_r32WidthMM; }
    float GetHeightMM() const { return m_r32HeightMM; }

    void SetBackgroundColor(const g3dColor& rclrBackground)
    {
        m_clrBackground = rclrBackground;
    }
    const g3dColor& GetBackgroundColor() const { return m_clrBackground; }

    void createDrawWindow();
    QStackedWidget* getDrawWindow() const { return m_drawMain; }

    //2d plot
    bool createCurveWidget();
    void showXYPlot(omuPrimTuple plotData, const QString& title, const QString& xLabel, const QString& yLabel);
    void showLogPlot(omuPrimTuple plotData, const QString& title, const QString& xLabel, const QString& yLabel);
    void clearXYPlot();
    // unprotected members
    QStackedWidget* m_drawMain;
    sw_Plot2dInterface* m_plot2d;
    fmdWindow m_wndDrawBuffer; // 8, 1
    // Each viewport will have up to 2 windows: double
    // buffered and overlay;
    // (with the current design it will have either 
    // the double buffered alone or the overlay and
    // the double buffered windows)

    GLuint m_uEmulateOverlayDispList; // 16, 4
    // Display list used when emulating overlays
    // This is 0 until allocated through OpenGL
    bool m_bValidXorOverlayDisplayList; // 20
    // true if we are emulating overlays and the viewport display list
    // was the last thing drawn into the viewport

    bool m_bUseAnimationPool; // 21
    // Controls usage of display lists for animation
    // drawing (display lists are used for animation 
    // only if BOTH m_bUseGenericPool and
    // m_bUseAnimationPool are enabled)

    // Both m_bUseGenericPool and m_bUseAnimationPool
    // are:
    // - set on fmdOGLCtx::Monitor::CreateVP() and
    //   fmdOGLCtx::Monitor::RebindVP()
    // - used on
    //   fmdOGLCtx::Monitor::OGLSketch(),
    //   fmdOGLCtx::Monitor::OGLDraft(),
    //   fmdOGLCtx::Monitor::OGLPaint()

    bool m_bNeedsRepainting; // 22
    // true from the moment a viewport gets an exposure
    // until the moment the next Paint or Draft operation
    // is finished; note that Sketch does not affect this
    // (exposures shouldn't happen while sketching...)
    // if fmdOGLCtx::Monitor::m_bUseSoftware is true
    // this variable won't be set to true if we can copy
    // the 'back buffer' pixmap to the viewport area
    bool m_bDynamicRepaint; // 23
    // if true, when the repaint is handled, backing store
    // will not be available after the repaint.
    uint m_u32ExposeNum; // 24, 6
    // There is a module variable that is incremented and
    // copied to this variable whenever the ExposeProc is 
    // going to be invoked on this viewport;
    // The ExposeProc always processes the viewport that 
    // got the most current Expose

    bool m_bOverlayOnly; // 28, Only overlay needs to be repainted
    bool m_bSysExpose;   // 29, Expose was from the system
    int m_nSysExpose;   // 32, 8 Number of back-to-back invalidations
                    // from system Expose events

    fmdViewport* m_pNext; // 40, 5
    fmdViewport* m_pPrev; // 48, 6
    // Used to build a double linked list of
    // fmdOGLCtx::fmdViewport's; fmdOGLCtx::m_pViewportListHead
    // points to the head of this list

    bool addTimeout(int nMilliSec, void (*pFunction)(int), int nUserData);

public slots:
    void onTimeout();
    void onChore();

private:
    const int m_knId; // 56, 14
    const ParentWindow m_kwndParent; // 64, 8

    float m_r32WidthMM; // 72, 18
    float m_r32HeightMM; // 76, 19

    g3dColor m_clrBackground; // 80, 20; 84, 21; 88, 22; 92, 23

    // todo, QTimer* m_pTimerAnim; // 96, 12
    // todo, QApplication* m_pApp; // 112, 14

    void (*m_pfnAnimCallback)(int); // 120, 15
    int m_nAnimData; // 128, 32
};
#endif // #ifndef fmdViewport_h
