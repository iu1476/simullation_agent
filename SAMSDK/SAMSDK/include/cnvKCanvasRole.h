// -*- mode: C++ -*-
#ifndef cnvKCanvasRole_h
#define cnvKCanvasRole_h

//
// Begin Local Includes
//
#include <qwindowdefs.h>
#include <cnvKGuiClntBase.h>
#include <cnvKKerSrvrBase.h>
#include <cnvKPostStk.h>
#include <cnvKPrintAttrs.h>
#include <cnvKSessionGraphicsStartFrag.h>
#include <sesKSessionState.h>
#include <g3dCamera.h>
#include <omiSingletonExplicit.h>
#include <cowListInt.h>
#include <QString>

//
// Forward delcarations
//
class smgSceneManagerRole;
class medMediaRole;
class medMonitor;
class medMovie;
class medPrinter;
class cnvKDerivedDO;
class cnvKSessionFragment;
class cnvKSessionPrintFragment;
class cnvKSessionViewFragment;
class cnvKViewportFragment;
class cnvKViewportLayerFragment;
class cnvCPostingData;
class cnvCViewData;
class QString;
class QPixmap;
class cnvKPixelFormatAttrs;
class cnvKClipboardOwner;

//
// Class definition
//

class cnvKCanvasRole : 
    public omiSingletonExplicit<cnvKCanvasRole>, 
    public cnvKKerSrvrBase
{
    friend class cnvKPostStk;
    friend class kerKernelActor;
    cnvKCanvasRole(smgSceneManagerRole*, medMediaRole*);
    // The Initialize method should be eliminated and all initialization
    // should be completed by the constructor.
    void Initialize();


    // Class Interface:
public:

    ~cnvKCanvasRole();

    //
    // Incomming Message interface to this role
    //
    virtual int CreateConfig(const  void*);

    virtual int DeleteConfig(const  void*);

    virtual int ExposeViewport(const  void*); // Expose the Viewport.

    virtual int ExposeOverlay(const  void*); // Expose the Viewport.

    virtual int ModifyConfig(const  void*);

    void ChangeDefAttr(const QString&, const QString&, const QString&, int, int);

    virtual int SetViewId(const void*);

    virtual int MaximizeGeometry(const void*);

    virtual int MinimizeGeometry(const void*);

    virtual int CreateInitialView(const void*);

    virtual int ClipboardCopy(const void*);

    virtual int SpacewareEvent(const void*);

    virtual int PrintScreen();
    QImage GetScreen();
    //
    // Outgoing Message interface to this role
    //
    //
    // Local interface to this role
    //
    const cnvKPostStk& Stack() const
    {
        return (const cnvKPostStk&)sesKSessionState::Instance()->ConstGetPostings();
    }

    const cnvKPrintAttrs& PrintAttrs() { return *m_pPrintAttrs; }

    // These 2 methods allow us to catch any changes to the print attributes
    void SetPrintAttrs(bool prtVpDec, bool prtVpBac, bool prtCompass,
        sesCHardCopyColorEnm clr, bool prtDelFiles, bool b256Color = true)
    {
        m_pPrintAttrs->SetPrintAttrs(prtVpDec, prtVpBac, prtCompass, clr, prtDelFiles, b256Color);
    }

    void SetPrintCommand(const QString& strPrintCommand)
    {
        m_pPrintAttrs->SetPrintCommand(strPrintCommand);
    }


    //
    // Canvas Commands 
    //

    int CreateView(const QString&, float, float, float, float, bool, bool, sesCTitleStyleEnm, const QString&);

    void SetViewStack(int vid, int stackId);

    void CreateCurve(int vid, omuPrimTuple plotData, QString title, QString xLabel, QString yLabel, bool isLog);
    void ClearCurve(int vid);

    void MoveView(int vid, float x, float y);

    void DeleteView(int vid, bool deleteFromSession = true);

    void RaiseView(int vid);

    void LowerView(int vid);

    void MaximizeView(int vid);

    void MinimizeView(int vid);

    // -1 - default, 1 - animate, 0 - don't animate
    void RestoreView(int vid, int animate = -1);

    void setRestoredConfig(int  vid, float  x, float  y, float  width, float height);

    void setIconOrigin(int  vid, float  x, float  y);

    void ReconfigView(int  vid, float  x, float  y, float  width, float height);

    void ModifyViewDecorations(int  vid, bool _bv, bool _tv, bool _ov, QString _str, sesCTitleStyleEnm _style);

    void MakeCurrent(int vid);

    void Front(int vid);

    void Fit(int vid);

    int CreateAnnotation(const QString&,
        float         x,
        float         y,
        const QString& str,
        const QString& fnt,
        const QString& color,
        float         red,
        float         green,
        float         blue
    );

    void ChangeAnnotation(int           vid,
        float         x,
        float         y,
        const QString& str,
        const QString& fnt,
        const QString& color,
        float         red,
        float         green,
        float         blue
    );

    //  method called to send an enlarge message to the canvas gui since
    //  config calculation now occure on the Kernel side
    void EnlargeCnv(float dx, float dy);

    int CreateLeader(const QString&,
        float       x,
        float       y,
        float       x2,
        float       y2,
        const QString& color,
        float       red,
        float       green,
        float       blue,
        int         lw,
        int         ls
    );


    void ChangeLeader(int         vid,
        float       x,
        float       y,
        float       x2,
        float       y2,
        const QString& color,
        float       red,
        float       green,
        float       blue,
        int         lw,
        int         ls
    );

    void SetDefTextAttr(const QString& _c, const QString& _f);

    void SetDefArrowAttr(const QString& _c, int, int);

    void GetCanvasObjsBoundingBoxMM(
        int* pnCanvasObjectsIDs,
        int nCanvasObjectsCount,
        float* prLeftMM,
        float* prBottomMM,
        float* prWidthMM,
        float* prHeightMM,
        bool    bExcludeDecor
    ) const;

    void PrintTo(
        sesCHardCopyFormatEnm hardcopyFormat,
        QString strFileName,
        const QString& kstrPrintCommand,
        unsigned uNumCopies,
        int* pnCanvasObjectsIDs,
        int nCanvasObjectsCount,
        cnvKPrintAttrs* pPrintAttrs,
        const cnvKPixelFormatAttrs* pfaRgb,
        bool bIsCompressed = 0,
        medMovie* pMovie = 0
    );

    void PrintToPrinter(
        const QString& kstrPrintCommand,
        int copies,
        int* vpArr,
        int vpLength
    );

    void PrintToFile(
        QString fname,
        sesCHardCopyFormatEnm fmt,
        int* vpArr,
        int vpLength,
        bool  isCompressed = false
    );

    void RefreshViewport(int nViewportId) const;
    void RefreshAllViewports() const;
    // These two methods should be reviewed (and possibly merged with)
    // RefreshUp, RefreshDown, RefreshAll, and CheckRefresh
    void RebindAllViewports();
    // To be called after setting the viewport graphics options


    //////////////////////
    // View Manipulation commands
    void vmPan(int id, const QString& layer,
        double dx, double dy, bool vpPan = false, bool bAsMovie = false);
    void vmRotate(int id, const QString& layer,
        g3dVector& axis, sesCRotationOptionEnm option, bool bAsMovie);
    void vmMagnify(int id, const QString& layer,
        double   percent, sesCMagnifyStyleEnm style, bool bAsMovie);
    void vmBoxZoom(int id, const QString& layer,
        g3dPoint& pStart, g3dPoint& pEnd, bool bAsMovie);
    void vmFit(int id, const QString& layer, bool bRefresh = true);
    void vmSetView(
        int nViewportId,
        const QString& strLayerName,
        float Near,
        float Far,
        float width,
        float height,
        float rFieldOfView,
        g3dProjectionEnum persp,
        bool bMovieMode,
        bool bFarPlaneLocked,
        bool bFieldOfViewProvided,
        g3dPoint& pos,
        g3dVector& up,
        g3dPoint& target,
        float viewOffsetX,
        float viewOffsetY
    );
    void vmSetPreciseView(int id, const QString& layer,
        g3dVector direction, g3dVector up);

    // do not support layers
    void ApplySavedView(
        int nViewportId,
        const QString& strLayerName,
        g3dSavedViewIdEnum eSavedViewId
    );
    void vmCycle(int id, bool cycleBack);
    void ApplyViewportView(
        int  nViewportIdDest,
        const QString& strLayerNameDest,
        int nViewportIdSource
    );



    void vmSaveView(g3dSavedViewIdEnum cannedFace,
        float Near, float Far, float width, float height,
        g3dProjectionEnum persp,
        g3dPoint& pos, g3dVector& up, g3dPoint& target,
        float viewOffsetX, float viewOffsetY,
        bool movieMode, bool fitFlag);


    static void ValidateViewArgs(
        float rNearPlane,
        float rFarPlane,
        float rWidth,
        float rHeight,
        float rFieldOfView,
        g3dProjectionEnum projectionMode,
        const g3dPoint& pointCameraPos,
        const g3dVector& vectorCameraUpDirection,
        const g3dPoint& pointCameraTarget,
        bool bIsLayer,
        bool bMovieMode,
        bool bFarPlaneLocked,
        bool bFieldOfViewProvided
    );
    // Checks that the values provided are valid to be applied to a view camera
    // If they are not throws an exception
    static void ValidateViewVectors(
        const g3dVector& vectorCameraForwardDirection,
        const g3dVector& vectorCameraUpDirection
    );
    // Verifies that neither of the vector has zero length and 
    // that they are not parallel to each other
    // If these conditions are not met it throws an exception.

    static void ValidateViewportSize(float rWidth, float rHeight, bool isMinimized = false);
    // Checks whether the dimensions are valid for a viewport
    // If they are not throws an exception.

    //////////////////////
    // map current module into current viewport
    void Map();

    //////////////////////
    // current viewport accessor
    int CurrentViewport() const { return  curVp; }

    void GetViewportRGBMap(int* vpArr,
        int   vpLength,
        uchar** rgbArray,
        int* width,
        int* height,
        int* channels,
        bool    bWantBGR,
        bool    bFlip,
        bool    bCaptureDeco,
        bool    captureBkgrd,
        bool    captureCompass);

    //////////////////////
    // monitor and printer and mediaRole accessors
    medMediaRole* GetMediaRole() const { return m_pmedMediaRole; }
    medMonitor* GetMonitor() const { return m_pmedMonitor; }
    medPrinter* GetPrinter() const { return m_pmedPrinter; }

    //////////////////////
    // dimensions of the draw area

    double GetDrawingAreaXOrigin() const;
    double GetDrawingAreaYOrigin() const;
    double GetDrawingAreaWidth() const;
    double GetDrawingAreaHeight() const;

    //Animation
    int BeginAnimation(
        medMovie& cMovie,
        int* pnCanvasObjectIDs,
        int         nCanvasObjectsCount,
        bool        bCaptureDecorations,
        bool        bCaptureBackground,
        bool        bCaptureCompass);
    int AddAnimationFrame(
        int* pnCanvasObjectIDs = 0,    // Overrides list sent to BeginAnimationm
        int         nCanvasObjectsCount = 0); // if supplied.
    int EndAnimation();

private:

    void SortCanvasObjectsIDs(
        int* const pnCanvasObjectsIDs,
        int* const pnCanvasObjectsCount
    ) const;
    // Sorts the array of canvas objects ids passed in so
    // that when printing those ids appear in the proper 
    // stacking order (as the one displayed on the screen).
    // This method also determines the real number of canvas
    // objects to be printed by not counting invalid ids nor
    // duplicate ids (that number is returned on the second
    // argument

//
// Data Memebers
//
    smgSceneManagerRole* m_psmgSceneManagerRole; // 56, 7
    medMediaRole* m_pmedMediaRole; // 64, 8
    medMonitor* m_pmedMonitor; // 72, 9
    medPrinter* m_pmedPrinter; // 80, 10
    cnvKPrintAttrs* m_pPrintAttrs;   // 88, 11 savePicture object attributes.
    cnvKClipboardOwner* m_clipboardOwner; // 96, 12

    //
    // Command Fragments
    //
    cnvKSessionGraphicsStartFrag m_SessionGraphicsStartupFragment; // 104
    // session.defaultGraphicsOptions
    // NOT A POINTER. CREATED WITH THE ROLE.

    cnvKSessionFragment* m_pSessionFragment; // 720, 90
    // Viewport, Text & Arrow c'tors, repositories & defaults
    // and graphics options (default & current)
    cnvKSessionPrintFragment* m_pSessionPrintFragment; // 728, 91
    // session print commands & objects 
    cnvKSessionViewFragment* m_pSessionViewFragment; // 736, 92
    // View related commands within the session

    cnvKViewportFragment* m_pViewportFragment; // 744, 93
    // Implements most viewport interface methods & members
    cnvKViewportLayerFragment* m_pViewportLayerFragment; // 752, 94
    // Provides access to viewport.view

    float cnvX; // 760, 190
    float cnvY; // 764, 191
    float cnvWidth; // 768, 192
    float cnvHeight; // 772, 193
    float minVpWidth; // 776, 194
    float minVpHeight; // 780, 195
    int postID;  // 784, 196 used to assign id to postings just increment each time
    int lastVID;  // 788, 197 HACK: used to support MakeLastCurrent command.
    int curVp; // 792, 198

    QString ComputeVpTitle(const cnvCViewData&);

    // used to managed displayed object settings for viewports that
    // are made current.
    cowListInt createdNeverCurrent; // 800
    // data sent on createconfig message.  This message is sent once from
    // the gui on initialize and inform the Kernel of the drawing area window
    // and the delata change of h/w that accounts for a viewports decorations.
    WId parentWindow; // 832, 104
    float hOffset; // 840, 210
    float wOffset; // 844, 211

    // Animation Data
    medMovie* m_pAnimMovie; // 848, 106
    int* m_pAnimCanvasObjIDs; // 856, 107
    int m_nAnimObjCount; // 864, 216
    bool m_bAnimCaptureDecorations; // 868
    bool m_bAnimCaptureBackground; // 869
    bool m_bAnimCaptureCompass; // 870

    //  Data and methods to maintain derived DO list.  For each viewport
    //  created a derived DO must be created as well to handle the drawing
    //  of annotations.  When a viewport is deleted the derived DO must be 
    //  deleted as well

    int numDO;            // 872, 218 number of derived DOs 1 per viewport
    int* vpArray;          // 880, 110 vp associated with DO
    cnvKDerivedDO** DOarray; // 888, 111 an array of derived DO instances
    void AddDO(int);
    void RemoveDO(int);

    //  Methods to redraw in viewports above or below the given posting

    void RefreshUp(int, int  slot = -1);
    void RefreshAll();
    void RefreshDown(int, IdListType, int  slot = -1);
    IdListType getIntersectingVPs(int, int  slot = -1);

    //////////////////////
    // utility function that checks which viewport intersect with given posting
    void CheckRefresh(int id);
    int* refreshArray;   // 896, 112 array that holds viewport ids that need refresh

    //////////////////////
    // utility function to get mutatable posting stack
    cnvKPostStk& MutStack()
    {
        return (cnvKPostStk&)sesKSessionState::Instance()->GetPostings();
    }

    // functions used for placing icons on the canvas
    bool IsIconSlotOccupied(int vid, double x, double y) const;
    void GetFreeIconSlot(int vid, double& iconx, double& icony) const;


    //
    // Copy constructor and operators with no definitions:
    //

    cnvKCanvasRole(const cnvKCanvasRole&);
    cnvKCanvasRole& operator=(const cnvKCanvasRole&);
    int operator==(const cnvKCanvasRole&) const;
    int operator!=(const cnvKCanvasRole&) const;

    //
    //  Nested cnvKGuiClient class.  No reply methods need be implemented
    //
    class cnvKGuiClient : public cnvKGuiClntBase
    {
    public:

        // constructor/destructor
        cnvKGuiClient();

        ~cnvKGuiClient();

    private:

        // copy and assignment not provided
        cnvKGuiClient(const cnvKGuiClient&);// explicitly not provided

        cnvKGuiClient& operator = (const cnvKGuiClient&);  // explicitly not provided
    };

    cnvKGuiClient* proxy; // 904, 113
};

#endif  // #ifdef cnvKCanvasRole_h