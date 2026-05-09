#ifndef medMonitor_h
#define medMonitor_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

#include <g3dPoint.h>
#include <g3dTypes.h>
#include <sesCCanvasEnums.h>
#include <qwindowdefs.h>

//
// Forward declarations
//

class g3dColor;
class medFrame;
class medScene;
class medPrinter;
class medAnimator;
class medGraphicsInfo;
class omuPrimTuple;
class sesCGraphicsOptions;

//
// Class definition
//

class medMonitor
{
public:

    medMonitor();
    virtual ~medMonitor();

    ///////////////////////
    // Attributes
    virtual void Width(float) = 0;
    virtual void Height(float) = 0;
    virtual void Foreground(const g3dColor&) = 0;
    virtual void Background(const g3dColor&) = 0;
	virtual void Background(const g3dColor& clr, const g3dColor& clrBottom)=0;

    virtual void SetGraphicsOptions(const sesCGraphicsOptions&) = 0;
    // Set the driver mode of operation
    // To implement this as an all or nothing for the these arguments
    // we cannot have seperate methods.
    virtual const sesCGraphicsOptions& ConstGetGraphicsOptions() const = 0;

    // Legacy methods to access some of the graphics options
    virtual sesCDriverEnm GetDriverEnm() const = 0;
    virtual bool  GetDoubleBuffer() const = 0;
    virtual bool  GetEnableDisplayLists() const = 0;

    ///////////////////////
    // Selection attributes
    virtual void BoxApMin(const g3dPoint&) = 0;
    virtual void BoxApMax(const g3dPoint&) = 0;
    virtual void ApertureType(g3dApertureTypeEnum) = 0;
    virtual void AreaAp(const g3dListPoint&) = 0;
    virtual void HitCriteria(g3dHitCriteriaEnum) = 0;

    ///////////////////////
    // Viewport Management
    virtual WId CreateVP(int vp) = 0;  // Creates and Binds a viewport
    virtual void SetVPHandle(int vp,	  // Provides handle to viewport window
        WId wndViewport) = 0;
    virtual void SetVPStack(int vp, int id) = 0;  // set the viewport`s stackWindow
    virtual void CreateCurve(int nVPid, omuPrimTuple plotData, QString title, QString xLabel, QString yLabel, bool isLog) = 0;  // Create the curve
    virtual void ClearCurve(int nVPid) = 0;  // Clear the curve
    virtual void ResizeVP(int vp) = 0;  // Resizes a viewport
    virtual void RebindVP(int vp) = 0;  // Rebinds the viewport to a renderer
    virtual void DeleteVP(int vp) = 0;  // Deletes a viewport
    // Exposes a viewport from renderer 
    //   If bAsDynamic is 'true', backing store will not be retained for the update
    virtual bool ExposeVP(int vp, bool bAsDynamic = false, bool bOverlayOnly = false) = 0;
    // state
    // -   true:  if successful.
    // -   false: if a redraw required

    ///////////////////////
    // Refresh Callback. This is used if the implementation requires
    // a client of this class to issue another redraw of the underlying scene
    // This can be utilized in a variety of normal conditions (exposure 
    // processing) as well as exceptional conditions (running out of 
    // display list memory, or serious GL errors).
    virtual void RefreshCB(void (*)(int vp, bool bOverlayOnly, bool bAsDynamic)) = 0;

    ///////////////////////
    // Animation Callback. Used for object based animation support
    virtual void AnimCB(void (*)(int vp), float sec, int vp, int data) = 0;

    ///////////////////////
    // Drawing and Picking Scenes.
    // DEVNOTE:  nFlags&1 indicates an update in dynamics
    virtual void Draft(int vp, medScene&,
        int* pnVisMapID = 0,
        int nFlags = 0) = 0;
    virtual void Paint(int vp, medScene&,
        int* pnVisMapID = 0,
        int nFlags = 0) = 0;
    virtual void Sketch(int vp, medScene&) = 0;
    virtual void ASelect(int vp, medScene&) = 0;
    virtual void DSelect(int vp, medScene&) = 0;

    // Probe methods
    virtual uint Query(int nVisMapID, int nX, int nY, int nRange = 0) = 0;
    virtual uint Query(int nVisMapID, float fX, float fY, float fRange = 0.f) = 0;
    virtual void   Release(int* pnVisMapID) = 0;

    ///////////////////////
    // Display list Management
    virtual void DumpGenericPool() = 0;
    virtual void DumpAnimationPool() = 0;
    virtual void EnableAnimationPool(int vp, bool) = 0;

    ///////////////////////
    // Cursor management.  Set new cursor returning current cursor.
    // For NT this will temporarily set the cursor.  
    // It will be reset by the gui's cursor on the next cursor redraw.
    // On unix the cursor would have to be reset when no longer needed.
    virtual void SetAmbiguousCursor(int vp, bool ambiguous = true) = 0;


    ///////////////////////
    // Window specific routines
    // These were never really abstracted, but are placed here for closure 
    // of med abstraction level.
    virtual void Parent(WId nParent) = 0;
    ///////////////////////
    // Query monitor resolution
    virtual float GetXRes() const = 0;
    virtual float GetYRes() const = 0;

private:

    //////////////////////
    // Hidden
    medMonitor(const medMonitor&) = delete;
    medMonitor& operator=(const medMonitor&) = delete;
    int operator==(const medMonitor&) const = delete;
    int operator!=(const medMonitor&) const = delete;
};

#endif  // #ifdef medMonitor_h
