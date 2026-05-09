/* -*- mode: c++ -*- */
#ifndef mdmGManipulator_h
#define mdmGManipulator_h


// Begin local includes

#include <QObject>
#include <mdmCMouseInfo.h>


// Forward Declarations

class QTimer;
class QCursor;
class mdmGManipulatorEventHandler;
class qryGDictProxy;


// Class definition

class mdmGManipulator : public QObject
{
    Q_OBJECT

public:

    // Message ID's.
    enum
    {
        ID_MOTION_TIMER,
        ID_LAST
    };

    // Manipulator types.
    enum ManipType
    {
        QUICK_VIEWMANIP,
        SELECTION,
        VIEWMANIP_MODE,
        REGULAR_MODE
    };

    // Constructor.
    mdmGManipulator(
        ManipType type = REGULAR_MODE   // Manipulator type.
    );

    // Destructor.
    ~mdmGManipulator();

    // Sets the event handler object.
    void setEventHandler(mdmGManipulatorEventHandler* handler)
    {
        m_eventHandler = handler;
    }

    // Installs the manipulator on viewports.
    void install();

    // Uninstalls the manipulator on viewports.
    void uninstall();

    // Suspends the manipulator.
    void Suspend();

    // Resumes the manipulator.
    void Resume();

    // Sets the cursor to be used for the associated viewports.
    void setCursor(QCursor* cursor) { m_cursor = cursor; }

    // Returns the cursor to be used for the associated viewports.
    QCursor* getCursor() { return m_cursor; }

    // Sets the time interval for the mouse-pause timer.
    static void setMousePauseTime(int);

    // Returns the time interval for the mouse-pause timer.
    static int getMousePauseTime() { return m_mousePauseTime; }

protected slots:
    // Message handler for a timer to process motion events with the
    // mouse-paused state.
    void onProcessMousePause();

protected:

    // Event handler for associated viewports.
    static bool InputCB(int, void*, void*, bool);

    // Resets the timer for reporting a mouse-pause.
    void ResetMousePauseTimer();
    void ClearMousePauseTimer();

    // Query callback for viewport container changes.
    static void ViewportQueryCB(void*, bool);

    // Methods for handling various types of mouse events.
    bool HandleArmEvent(const mdmCMouseInfo&);
    bool HandleDragEvent(const mdmCMouseInfo&);
    bool HandleClickEvent(const mdmCMouseInfo&);
    bool HandleDoubleClickEvent(const mdmCMouseInfo&);
    bool HandleMotionEvent(const mdmCMouseInfo&);
    bool HandleCrossingEvent(const mdmCCrossingInfo&);

    // Methods for converting the given coordinate in pixel to that in
    // millimeter.
    float ConvertX(int pixelX);
    float ConvertY(int pixelY);

private:

    static float m_widthPixelToMM;    // Conversion factor in X-direction.
    static float m_heightPixelToMM;   // Conversion factor in Y-direction.
    static int m_mousePauseTime;      // Time interval for mouse-pause timer.

    // Installation state.
    enum InstallState
    {
        NOT_INSTALLED,  // Not installed.
        INSTALLED       // Installed.
    };

    // Action transition state.
    enum TransitionState
    {
        NONE,           // No action in progress.
        CLICK_OR_DRAG,  // Either a click or a drag started.
        DRAG,           // In process of doing a drag.
        MULTI_CLICK,    // Multi click is possible. (not used)
        SUSPEND         // Manipulator is suspended. (not used)
    };

    ManipType m_type;                 // 8, 2 Manipulator type.
    QCursor* m_cursor;               // 16, 2 Cursor used for associated viewports.
    InstallState m_installState;      // 24, 6 Installation state.
    bool m_isSuspended;               // 28 true if the manipulator is suspended.
    TransitionState m_actionState;    // 32, 8 Action transition state.

    int m_viewportHeight;             // 36, 9 Height of the currently associated viewport.
    int m_dragThreshold;	      // 40, 10 Threshold used to disambiguate a drag from a click.
    mdmCMouseInfo m_mouse;           // 48 Mouse information.
    int m_prevButtonState;            // 152, 38 Previous button state of the mouse.

    mdmGManipulatorEventHandler* m_eventHandler;  // 160, 20 Event handler.
    QTimer* m_motionTimer;           // 168, 21 Timer for reporting a mouse-pause.
    qryGDictProxy* m_viewportProxy;  // 176, 22 Proxy for viewport container.
};


#endif  // #ifdef mdmGManipulator_h