#ifndef fmdMonitor_h
#define fmdMonitor_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes 

#include <g3dTypes.h>
#include <g3dColor.h>
#include <g3dPoint.h>


#include <medMonitor.h>
#include <sesCGraphicsOptions.h>


//
// Forward declarations
//

class fmdViewport;
class QApplication;
class QWindow;
class QCursor;
class QTimer;

//
// Class definition
//

class fmdMonitor : public medMonitor
{
public:
    fmdMonitor(QApplication* pAppContext, bool bAttachedToGui);
    ~fmdMonitor();

    enum { maxWindows = 3 };

    QApplication* GetApp() const { return m_kpAppContext; }

    ///////////////////////

    virtual void ApertureType(g3dApertureTypeEnum a) { m_aperture = a; }
    virtual void AreaAp(const g3dListPoint& a) { m_aSelectorArea = a; }
    virtual void BoxApMax(const g3dPoint& p);
    virtual void BoxApMin(const g3dPoint& p);
    virtual void HitCriteria(g3dHitCriteriaEnum e) { m_eHitCriteria = e; }
    // Selection settings
    // This method is not inherited from medMonitor

    virtual void Background(const g3dColor& clr)
    {
        m_clrBackground = m_clrBackgroundMiddle = m_clrBackgroundBottom = clr;
        m_bBackgroundRamp = false;
    }
    virtual void Background(const g3dColor& clr, const g3dColor& clrBottom);
    virtual void Foreground(const g3dColor& clr) { m_clrForeground = clr; }
    virtual const g3dColor& GetForeground() const { return m_clrForeground; }
    virtual const g3dColor& GetBackground() const { return m_clrBackgroundMiddle; }
    virtual const g3dColor& GetBackgroundTop() const
    {
        return (!m_bBackgroundRamp) ? m_clrBackgroundMiddle : m_clrBackground;
    }
    virtual const g3dColor& GetBackgroundBottom() const
    {
        return (!m_bBackgroundRamp) ? m_clrBackgroundMiddle : m_clrBackgroundBottom;
    }

    // Obsolete methods to retrieve graphics options
    virtual sesCDriverEnm GetDriverEnm() const;
    virtual bool GetDoubleBuffer() const;
    virtual bool GetEnableDisplayLists() const;

    virtual void Height(float rHeight);
    virtual void Width(float rWidth);

    virtual void AnimCB(void (*pfnAnimCB)(int), float fSeconds, int nViewportId, int nUserData);

    virtual void RefreshCB(void (*pfnRefreshCB)(int vpid, bool bOverlayOnly, bool bAsDynamic)) { m_pfnRefreshCB = pfnRefreshCB; }

    virtual uint Query(int nVisMapID, int nX, int nY, int nRange = 0);
    virtual uint Query(int nVisMapID, float fX, float fY, float fRange = 0.f);
    virtual void Release(int* pnVisMapID);

    virtual void DumpGenericPool() {};
    virtual void DumpAnimationPool() {};
    virtual void EnableAnimationPool(int nVPid, bool bEnable) {};

    // Query to see if we are attached to the GUI for display on the screen. If false
    // this implies that we are operating in a "nogui" mode.
    bool AttachedToGui() const { return m_bAttachedToGui; }

    virtual void SetAmbiguousCursor(int nVPid, bool ambiguous);

    virtual void Parent(WId nParent);
    // Manage the collection of viewports

    virtual bool AllocVPList();		// Should only be called once
    virtual fmdViewport* FindVP(int nID) const;
    virtual void RebindVP(int nVPid);
    virtual void ResizeVP(int nVPid);
	void readINI();

protected:

    virtual void DestroyVPs();		// Deletes viewport structures
    virtual fmdViewport* InsertVP(fmdViewport* pVP);
    virtual void RemoveVP(int nID);

    QApplication* const m_kpAppContext; // 8, 1

    void (*m_pfnRefreshCB)(int vpid, bool bOverlayOnly, bool bAsDynamic); // 16, 2
    bool ExposeProc();

    fmdViewport* m_pViewportListHead; // 24, 3
    // First element of a double linked list of VPs

protected:

    QWindow* m_wndParent; // 32, 4
    QTimer* m_pTimerExpose; // 40, 5
    QCursor* m_pAmbiguousCursor; // 48, 6
    QCursor* m_pPreviousCursor; // 56, 7

    float		 m_r32ViewportWidthMM; // 64, 16
    float		 m_r32ViewportHeightMM; // 68, 17
    g3dColor		 m_clrForeground; // 72, 18; 76, 19; 80, 20; 84, 21
    static bool          m_bBackgroundRamp;

    g3dPoint		 m_ptSelectorBoxMin; // 88, 22; 92, 23; 96, 24; 100, 25
    g3dPoint		 m_ptSelectorBoxMax; // 104, 26; 108, 27; 112, 28; 116, 29
    g3dListPoint	 m_aSelectorArea; // 120
    g3dApertureTypeEnum m_aperture; // 152, 38
    g3dHitCriteriaEnum	 m_eHitCriteria; // 156, 39

    bool                 m_bAttachedToGui; // 160

private:

    static g3dColor	 m_clrBackground;
    static g3dColor	 m_clrBackgroundMiddle;
    static g3dColor	 m_clrBackgroundBottom;

    //////////////////////
    // Hidden
    fmdMonitor(const fmdMonitor&);
    fmdMonitor& operator=(const fmdMonitor&);
    int operator==(const fmdMonitor&) const;
    int operator!=(const fmdMonitor&) const;
};



/////////////////////////////////////////
// inline methods

inline sesCDriverEnm fmdMonitor::GetDriverEnm() const
{
    return ConstGetGraphicsOptions().GetGraphicsDriverEnum();
}


inline bool fmdMonitor::GetDoubleBuffer() const
{
    return ConstGetGraphicsOptions().GetUseDoubleBuffering();
}


inline bool fmdMonitor::GetEnableDisplayLists() const
{
    return
        ConstGetGraphicsOptions().GetGraphicsDriverEnum() == sesC_GLDriver &&
        ConstGetGraphicsOptions().GetUseDisplayLists();
}


inline void fmdMonitor::BoxApMax(const g3dPoint& p)
{
    m_ptSelectorBoxMax = p;
    m_aSelectorArea.Clear();
}


inline void fmdMonitor::BoxApMin(const g3dPoint& p)
{
    m_ptSelectorBoxMin = p;
    m_aSelectorArea.Clear();
}


inline void fmdMonitor::Height(float rHeight)
{
    assert(0.f <= rHeight);
    m_r32ViewportHeightMM = rHeight;
}

inline void fmdMonitor::Width(float rWidth)
{
    assert(0.f <= rWidth);
    m_r32ViewportWidthMM = rWidth;
}


#endif  // #ifdef fmdMonitor_h
