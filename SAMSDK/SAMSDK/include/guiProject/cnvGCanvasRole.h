/* -*- mode: c++ -*- */
#ifndef cnvGCanvasRole_h
#define cnvGCanvasRole_h


// Begin local includes 
#include <QObject>

#include <qwindowdefs.h>

#include <cnvGGuiSrvrBase.h>
#include <cnvGKerClntBase.h>

#include <cnvCListWindow.h>
#include <cnvGViewManipulationClients.h>
#include <cowListInt.h>
#include <cowListString.h>
#include <cowMapString2Int.h>
#include <gfwContextSwitchModule.h>
#include <omnSimpleCallback.h>


// Forward Declarations

class QCursor;
class QIcon;
class FXMDIWindowButton;
class FXMDIDeleteButton;
class FXMDIRestoreButton;
class FXMDIMinimizeButton;
class SAMMenuPane;
class QMainWindow;
class cmdGCommandDoneCB;
class cnvCBoundingBox;
class cnvCViewData;
class cnvGSAMViewManip;
class cnvGCanvasRole;
class cnvGCatiaViewManip;
class cnvGCmdDone;
class cnvGMdiChild;
class cnvGMdiClient;
class cnvGMoveObject;
class cnvGPostStackOrd;
class cnvGProEngineerViewManip;
class cnvGSelListMgr;
class cnvGSolidWorksViewManip;
class cnvGUnigraphicsViewManip;
class cnvGViewport;


// Type definitions

typedef omnSimpleCallback<cnvGCanvasRole> cnvGRoleCancelCB;

// prototype for event handling callback
typedef bool (*CBProc)(         // Callback procedure.
    int,           // Viewport ID.
    void*,        // Client data.
    void*,        // Callback data.
    bool           // Process event transition state only
    );

// structure definition for client data passed to callbacks
struct cnvGData
{
    cnvGViewport* post;
    cnvGCanvasRole* role;
};

enum cnvGLayout
{
    VIEWPORT_NONE,
    VIEWPORT_TOP,
    VIEWPORT_LEFT
};

// Class definition

class cnvGCanvasRole : public QObject, public cnvGGuiSrvrBase
{
    Q_OBJECT
public:
    friend class cnvGSelListMgr;
    friend class cnvGMdiClient;
    friend class cnvGViewport;

// private:
//     class cnvGJobClient;
//     friend class cnvGJobClient;

public:

    // Enum for event handler registrations on viewports.
    enum ViewportFlag
    {
        VIEWPORT_NONE,
        VIEWPORT_CURRENT,
        VIEWPORT_ALL
    };

    // Public Interface to find the singleton instance of this Role
    static cnvGCanvasRole* Instance();

    // Constructors, Destructor

    ~cnvGCanvasRole();

    void initialize();

    // IPC Messages received by erole.
    virtual int CreateView(const void*);
    virtual int MovePost(const void*);
    virtual int ResizePost(const void*);
    virtual int ReconfigPost(const void*);
    virtual int DeletePost(const void*);
    virtual int RaisePost(const void*);
    virtual int LowerPost(const void*);
    virtual int CurrentView(const void*);
    virtual int PostAttrChange(const void*);
    virtual int ChangeDefAttr(const void*);
    virtual int CreateText(const void*);
    virtual int CreateArrow(const void*);
    virtual int MaximizeViewport(const void*);
    virtual int MinimizeViewport(const void*);
    virtual int RestoreViewport(const void*);
    virtual int SetIconOrigin(const void*);
    virtual int SetRestoredConfig(const void*);

    //
    // IPC Messages sent by role.
    //
    void ModifyConfig(const omuPrimTuple*);
    void SpacewareEvent(const omuPrimTuple*);
    void PrintScreen();

    //  In support of canvas modes. a method for installing an event handler 
    //  on the canvas

    //  Methods called by the installers on the canvas toolbox buttons and
    //  pull right menu

    void  MakeCurrent();
    void  MakeCurrent(int, const QString&, bool forCurrency = true);

    //  Method to return the posting stack
    static const cnvGPostStackOrd& GetStack();

    //method called to see if only 1 annotation is selected

    //method called to see if any annotations are selected
    bool SomethingSelected()const;

    virtual int GetViewportHeight(int id) const;
    virtual int GetCanvasHeight() const;
    virtual double GetViewportApertureSize(int id) const;
    virtual double GetViewportClickX(int id) const;
    virtual double GetViewportClickY(int id) const;

    bool GetViewParameters(
        int id, double* nearPlane, double* width, double* height,
        double* viewOffsetX, double* viewOffsetY);

    //  Method to return info about the viewport
    //  Note: these methods MUST be virtual to avoid uphill calls

    virtual int GetViewportId(void*) const;
    virtual bool GrabViewport(int, bool) const;
    cnvGMdiClient* getCanvasMdi() { return drawWid; }
    //  Methods used to get default attributes from canvas
    const QString& GetCnvAnnoFont() const;
    const QString& GetCnvTextColor() const;
    const QString& GetCnvArrowColor() const;
    int               GetCnvLineWidth() const;
    int               GetCnvLineStyle() const;



    //  statics used in pix<->mm processing of postings
    static float               Xres;        // scale factor pixels to mm for x
    static float               Yres;        // scale factor pixels to mm for y
    static int                 cnvHeight;

    static int MMxToPix(float _x);
    static int MMyToPix(float _y);

    static float PixXtoMM(int _x);
    static float PixYtoMM(int _y);

    static int iconMMxToPix(float _x);
    static int iconMMyToPix(float _y);

    static float iconPixXtoMM(int _x);
    static float iconPixYtoMM(int _y);

    static cnvGMdiClient* drawWid;     // the drawing area widget
    QMainWindow* mainWin;
    cnvGRoleCancelCB* createCancelCB; // 72, 9

    void createMdiClient();
    void setMidClient(QMainWindow* mw, cnvGMdiClient* wid);

    void NewVP(QString, int, int, int, int, int, double,const cnvCViewData*);
    void SendVPWinToKER(int vid, WId id); // Send VP window handle to KER
    void SendCreateVpCmd();

    // Enum for event handler types on viewports.
    enum ViewportHandlerType
    {
        QUICK_VIEWMANIP,
        SELECTION,
        MODE
    };

    // methods to install/uninstall event handlers on viewports.
    virtual void InstallViewportEventHandler(
        int,                    // callback type (== enum ViewportHandlerType)
        CBProc,                 // callback
        void*,                 // client data
        int,                    // 1 = current viewport or 2 = all viewports (== enum ViewportFlag)
        QCursor* = 0          // cursor to be used (0 = no change)
    );
    virtual void RemoveViewportEventHandler(
        int                     // callback type (== enum ViewportHandlerType)
    );

    // method to initialize view manipulation clients
    void InitializeViewManipClients();

    void
        CreateContinuation(	        // called after the mode have cancled
            bool modeCancled        // true if none of the modes refused to cancel
        );                          // if true issue the create vp command

    static cnvGCanvasRole* getRole();

    //methods called to issue commands
    void  SendMoveMsg(int, int, int);
    void  SendReconfigMsg(int, int, int, int, int,
        int reconfigOrigin = 1,
        int reconfigWidth = 1,
        int reconfigHeight = 1,
        int allowSmallerThanMin = 1
    );
    void  CreateInitialView(cmdGCommandDoneCB*);
    void ClipboardCopy(int vpid);

    void resetDarwWid();
    // Query current and selected posting state
    int GetCurrentVP() const;

    //Accessor functions to class statics
    cnvGSelListMgr* SelList();     // selected mo list ptr
    static const cnvGViewport* CurrentView(); // current viewport ptr

    // method to add command to the cmd queue
    // returns whether it is clear to send
    // the command
    bool addCmd(QString);

    // returns true if the MDI client should avoid viewport repositioning.
    bool LayoutSuppressed() const;

    cnvGCmdDone* cb;            // 80, 10 command done callback
    cnvGCmdDone* CreateCB;      // 88, 11 command done callback

    // methods to queue exposures 
    void IgnoreExposures() { ignoreExposures = true; }
    bool IgnoringExposures() const { return ignoreExposures; }
    void ProcessExposures();
    bool inMiddleOfCreate()const { return creatingVP; }

    static void Finalize();

public Q_SLOTS:
    // Message handlers
    int onCmdNewViewport();

public:
    void setAnimations(bool val);
    bool getAnimations() const { return animations; }

    void setBusy(bool val);
    bool isBusy() const { return busy; }

    // Predefined Layouts
    int PredefinedLayout(int* vpIds, int numViewports, cnvGLayout layout = VIEWPORT_LEFT);

public:
    void CreateCmdReplied(bool cont);

    // Nested cnvGJobClient class.  No reply methods need be implemented
    class cnvGJobClient : public cnvGKerClntBase
    {
    public:
        // constructor/destructor
        cnvGJobClient();
        ~cnvGJobClient();
    private:
        // copy and assignment not provided
        cnvGJobClient(const cnvGJobClient&);
        cnvGJobClient& operator=(const cnvGJobClient&);
    };

    cnvGJobClient* proxy; // 520, 65

private:

    static cnvGCanvasRole* theInstance;  // singleton
    cnvGCanvasRole();                 // Constructor

    QString  reportBackStr; // 96, 12; 104, 13

    //  methods and data to facilitate canvas command processing
    //  commands will be queued so that if there is an outstanding command...
    //  the next command won't be called until the reply comes back

    // method executed after cmd replied
    void cmdReplied(bool cont);
    void CancelModes(bool forCurrency = true);
    void CancelContinuation(	// called after the mode have cancled
        bool modeCancled        // true if none of the modes refused to cancel
    );                          // if true issue the switch module command

    void UpdateViewportEventHandlers(cnvGViewport& newCurViewport);

    cowListString cmds;      // 112, 28 a list of outstanding commands

    //  canvas state data members needed by MO classes

    QIcon* mdiicon;            // 144 MDI Child window icon
    SAMMenuPane* mdimenu;        // 152 MDI Window Menu
    uint lastId; // 160, 40
    FXMDIWindowButton* windowBtn; // 168, 21
    FXMDIDeleteButton* deleteBtn; // 176, 22
    FXMDIRestoreButton* restoreBtn; // 184, 23
    FXMDIMinimizeButton* minimizeButton; // 192, 24

    //
    //  data member for stacking order of postings
    //

    cnvGPostStackOrd* stackOrd; // 200, 25

    //
    //  static data member storing the sole canvas role object
    //

    static cnvGCanvasRole* canvasRole;

    //
    //  static data members that keep track of postings on canvas
    //

    static cnvGViewport* currentView;    // current viewport ptr
    static cnvGViewport* newCurrentView; // current viewport ptr
    cnvGSelListMgr* selList;        // 208, 26 selected mo list ptr

    //
    //  data members to keep track of current attribute settings
    //

    QString    annoFontName;       // text font 216
    QString    textColor;          // text Color 232
    QString    arrowColor;          // text Color 248
    int                 lineWidth;    // 264, 66 annotation line width
    int                 lineStyle;    // 268, 67 annotation line style  
    QString    titleForeground;    // 272, 34; 280, 35 title foreground color
    QString    titleBackground;    // title background color
    QString    solidBorderColor;   // solid border color
    QString    vpColor;            // vp background color
    int                 shadowWidth;  // 336, 84 viewport shadow thickness
    bool                decVisible;   // 340 flag if decorations visible
    bool                titleVisible; // 341 flag if title visible
    cnvGRoleCancelCB* cancelCB; // 344, 43
    bool                enlargingX;   // 352 indicator enlarging canavs width
    bool                enlargingY;   // 353 indicator enlarging canavs height
    bool                isMapped;     // 354 flag for loczone mapped state
    // data members to queue exposures 
    bool                ignoreExposures; // 355 
    cowListInt         exposeList;   // a list of outstanding  exposures
    cowListInt         exposeOverlayList;//list of outstanding ovly exposures
    bool                creatingVP; // 424

    ViewportFlag viewManipCBLocation; // 428, 107 where view-manip callback is registered
    ViewportFlag selectionCBLocation; // 432, 108 where selection callback is registered
    ViewportFlag modeCBLocation;      // 436, 109 where mode callback is registered

    // data members for view manipulation clients
    cnvGSAMViewManip* vmClientSAM; // 440, 55
    cnvGCatiaViewManip* vmClientCatia; // 448, 56
    cnvGProEngineerViewManip* vmClientProEngineer; // 456, 57
    cnvGSolidWorksViewManip* vmClientSolidWorks; // 464, 58
    cnvGUnigraphicsViewManip* vmClientUnigraphics; // 472, 59
    cnvGHyperViewViewManip* vmClientHyperView; // 480, 60

    cmdGCommandDoneCB* createDoneCB; // 488, 61

    class ContextSwitcher : public gfwContextSwitchModule
    {
    protected:
        void OnSwitchCompletion(bool sucess, bool newType);
    };

    // handles module switch based on currency change
    gfwContextSwitchModule* gfwModuleSwitcher; // 496, 62 
    QString               switchModuleName; // 504, 63; 512, 64

    int nVpOffset; // 528, 132
    bool animations; // 532
    bool busy; // 533
    uint lastCreatedId; // 536, 134 id of the most recently created viewport.
    bool suppressLayout; // 540
};

typedef omnSimpleCallback<cnvGCanvasRole> cnvGRoleCancelCB;

#endif  // #ifdef cnvGCanvasRole_h