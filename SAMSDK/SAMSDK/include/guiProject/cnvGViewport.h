/* -*- mode: c++ -*- */
#ifndef cnvGViewport_h
#define cnvGViewport_h

// Begin Local Includes
#include <omuPrimType.h>
#include <cnvCPostingData.h>
#include <sesGObjectToDisplayProxy.h>
#include <mmgGRemoteModeInstaller.h>

#include <QWidget>
#include <QEvent>

// Forward declarations
class cnvGMdiChild;
class sesGAssemblyDisplayProxy;
class cnvGViewportProxy;
class sesGLinkedVpCommandsProxy;

//
// class declaration
//
class cnvGViewport : public QWidget
{
    Q_OBJECT

        // Prototype for event handling callbacks
        typedef bool (*CBProc)(             // Callback procedure.
            int,               // Viewport ID.
            void*,            // Client data.
            void*,            // Callback data.
            bool               // Process event state transition only 
            );

    friend class cnvGCanvasRole;
    friend class cnvGMdiChild;

public Q_SLOTS:

    int onDeleted();
    int onConfigure();
    int onCmdCopyClipboard();
    int onSpaceware();
    void onTimeWheel();
    void onTimerSimultaneousEvent();

private:
    virtual void onLeftBtnRelease(QMouseEvent* event);
    virtual void onMiddleBtnRelease(QMouseEvent* event);
    virtual void onRightBtnRelease(QMouseEvent* event);

protected:
    virtual void mouseReleaseEvent(QMouseEvent* event) override;
    virtual void mouseMoveEvent(QMouseEvent* event) override;
    virtual void mousePressEvent(QMouseEvent* event) override;
    virtual void keyPressEvent(QKeyEvent* event) override;
    virtual void wheelEvent(QWheelEvent* event) override;
    virtual void enterEvent(QEvent* event) override;
    virtual void leaveEvent(QEvent* event) override;
    virtual void paintEvent(QPaintEvent* event) override;
    virtual void resizeEvent(QResizeEvent* event);
public:

    cnvGViewport(const cnvCViewData& msg, WId, QWidget* pf, cnvGMdiChild* p,uint opts = 0);

    ~cnvGViewport();

    void create();
    static const int minXsize;
    static const int minYsize;

    virtual QString RepositoryName();

    int  GetID() const { return objectID; }
    void SetID(int _id) { objectID = _id; }          // MOs have an identifier.
    void SetName(const QString& _name) { objectName = _name; }// MOs have a name.
    QString GetName() const { return objectName; }
    cnvGMdiChild* GetMdiFrame() { return myMdiFrame; }
    bool IsCustomTitle() const;
    void registerQueries();

    virtual void AnnounceReconfig(const cnvCPostingData&);

    void AnnounceIconOrigin(const cnvCPostingData&);

    void AnnounceNewPosting(const cnvCPostingData&);

    virtual void AnnounceChange(const cnvCPostingData&);

    void AnnounceRestore();

    void InstallViewManipCB(CBProc, void*);

    void RemoveViewManipCB();

    void InstallSelectionCB(CBProc, void*);

    void RemoveSelectionCB();

    void InstallModeCB(CBProc, void*);

    void RemoveModeCB();

    bool modeCBRegistered();

    void SendExposeMessage(bool bOverlay = false);

    //////////////////////////////////////////
    // Viewport parameters

    // Returns the icon pixel X location.
    int getIconX() const;

    // Returns the icon pixel Y location.
    int getIconY() const;

    // Returns the icon width in pixels.
    int getIconWidth() const;

    // Returns the icon height in pixels.
    int getIconHeight() const;


    //////////////////////////////////////////
    // Functions in support for picking

    // Returns the aperture size used for picking in this viewport (in mm). 
    double getApertureSizeMm() const;

    // Returns the most recent x click coordinate (in mm). 
    double getClickXMm() const;

    // Returns the most recent y click coordinate (in mm). 
    double getClickYMm() const;

    // Sets the aperture size used for picking in this viewport (in mm).
    void setApertureSizeMm(double amm);

    // Sets mouse pointer coordinates and the aperture size (in normalized coordinates).
    // These coordinates will be used for subsequent pick operations in viewport. In
    // order to restore normal picking behavior, call resetPick() and setApertureSizeMm().
    // This function is here to support resolution-independent picking. (expensive!)
    void setPick(double x, double y, double a);

    // Like above, but do not reset the aperture.
    void setPick(double x, double y);

    // Resets mouse pointer coordinates.
    void resetPick();

    // Converts normalized coordinates to pixels (expensive!)
    void convertNormalizedToPixels(double x, double y, int* xpix, int* ypix) const;

    // Converts pixels to normalized coordinates (expensive!)
    void convertPixelsToNormalized(int xpix, int ypix, double* x, double* y) const;

    // Converts length in mm to normalized coordinate.
    double convertMmToNormalized(double mm) const;

    // Freezes current view parameters. Subsequent conversions between
    // normalized and viewport coordinates will use the stored values, until
    // releaseViewParameters is called.
    void freezeViewParameters();

    // Releases frozen view paramters.
    void releaseViewParameters();

    // Sets the quick view manipulation mode for the viewport.  This method,
    // when the given flag is true, allows view manipulation event handlers to
    // request remembering the current event to use it later as the first event
    // being passed to the view manipulation mode callback.
    void setQuickViewManipMode(bool flag);

protected:
    CBProc GetViewManipCallback() { return viewManipCB; }
    void* GetViewManipCallbackData() { return viewManipPtr; }
    CBProc GetSelectionCallback() { return selectionCB; }
    void* GetSelectionCallbackData() { return selectionPtr; }
    CBProc GetModeCallback() { return modeCB; }
    void* GetModeCallbackData() { return modePtr; }

private:
    cnvGViewport(const cnvGViewport&);
    cnvGViewport& operator=(const cnvGViewport&);
    WId          childWId;
    QWidget* childWidget;
    QString      model;      // 208, 26; 216, 27 model associated with viewport
    QString      partName;   // 224, 28; 232, 29 part associated with viewport
    QString      odbName;    // 240, 30; 248, 31 odb associated with viewport
    QString      stepName;   // 256, 32; 264, 33 step associated with viewport
    QString      sketchName; // 272, 34; 280, 35 sketch associated with viewport
    QString      plotName;   // 288, 36; 296, 37 plot associated with viewport
    QString      titleString;// 304, 38; 312, 39 string used in title
    int           objectID; // 320, 80
    omuPrimType    typeToDisplay; // 328 viewport's type to display	
    QString      objectName; // 376, 47; 384, 48
    cnvGMdiChild* myMdiFrame; // 392, 49
    sesGObjectToDisplayProxy* stateProxy; // 400, 50
    sesGAssemblyDisplayProxy* displayProxy; // 408, 51
    cnvGViewportProxy* viewportProxy; // 416, 52
    sesGLinkedVpCommandsProxy* linkingProxy; // 424, 53

    mmgGRemoteModeInstaller instanceHideCB; // 432

    cnvCViewData viewData;   // 640, posting data
    CBProc viewManipCB;  // 768, 96 callback to handle view manipulations 
    void* viewManipPtr; // 776, 97 client data for the view callback
    CBProc selectionCB;  // 784, 98 callback to handle object-action selection
    void* selectionPtr; // 792, 99 client data for the object-action selection callback
    CBProc modeCB;     // 800, 100 callback to handle mode manipulations 
    void* modePtr;    // 808, 101 client data for the mode callback
    void* prevModePtr;// 816, 102 previous client data for the mode callback
    bool bConnectedToKER; // 824
    bool bDoQuery; // 825

    QTimer* pTimer;     // 832, 104 Autoscroll timer
    int nDragLeft;  // 840, 210 How far left to go
    int nDragJump;  // 844, 211 Jump this much
    int nDragX;     // 848, 212 Mouse position when scrolled
    int nDragY;     // 852, 213 Mouse position when scrolled

    bool gotRBtnDown;  // 864 true if received a Right Btn Down event

    bool            applyLinking; // 865 true if this viewport participates in command linking
    bool            linkingOn;    // 866 true if command linking is currently on
    bool            needToRememberEvent; // 867 true if the current event should be remembered for later use in mode callback for view manipulations
    bool            quickManip; // 868

    struct EventInfo
    {
        bool accurateClick; // 0, 0
        double mmApertureSize; // 8, 1
        double mmClickX; // 16, 2
        double mmClickY; // 24, 3
        QMouseEvent* event; // 32, 4
    };

    EventInfo* pendingEvent; // 872, 109
    QMouseEvent* prevEvent; // 880, 110
    QTimer* simEventTimer; // 984, 123

    // Remembers the given event (as the pending event) and current pick
    // settings.
    void rememberEvent(const QMouseEvent* ev, bool changeToPress = true);

    // Restores pick settings and returns the associated pending event.
    QMouseEvent restoreEvent();

    // Removes the pending event.
    void clearEvent();

    // Sends the pending event to the mode.
    void flushEvent();

    // Remembers the given button-release event if it occurs at almost the same
    // time as the previous button-release event occurred.  This method serves
    // as a (hacky) work-around for scenarios in which the user releases two
    // mouse buttons almost simultaneously such that a mode timing issue would
    // likely occur.
    bool handleSimultaneousEvent(const QEvent* event);

    struct ViewParameters
    {
        double nearPlane;
        double width;
        double height;
        double viewOffsetX;
        double viewOffsetY;
    };

    ViewParameters* frozenView; // 992, 124

    // Returns view parameters.
    bool getViewParameters(
        double* nearPlane,
        double* width,
        double* height,
        double* viewOffsetX,
        double* viewOffsetY
    ) const;

    double mmApertureSize; // 1000, 125
    double mmClickX; // 1008, 126
    double mmClickY; // 1016, 127
    bool accurateClick; // 1024

    void SetTitle();
    void UpdateIcon();

    static void QryCB(void* clientData, bool);
    static void ViewportCB(void*, bool);
    static void LinkingCB(void*, bool);

    void setPick(int x, int y);
    void normalizedClickToMm(double x, double y, double a, double* xmm, double* ymm, double* amm) const;
    void mmClickToNormalized(double xmm, double ymm, double amm, double* x, double* y, double* a) const;
};
#endif  // #ifdef cnvGViewport_h