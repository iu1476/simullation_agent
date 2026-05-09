/* -*- mode: c++ -*- */
#ifndef gtkGViewManipToolsetGui_h
#define gtkGViewManipToolsetGui_h


// Begin Local Includes
#include <SQTGAPI.h>
#include <SAMToolsetGui.h>
#include <omiSingleton.h>

#include <gtkGManipulatorEventHandler.h>
#include <gtkGViewManipClientList.h>
/*todo
#include <gtkGToolsOptionsForm.h>
#include <gtkGViewSpecifyForm.h>
#include <gtkGCompassDMClient.h>
*/
#include <mmgGModeInstaller.h>
#include <mmgGRemoteModeInstaller.h>
#include <omnSimpleCallback.h>


// Forward declarations

class SAMMenu;
class SAMToolButton;
class gtkGCustomViewForm;
class gtkGViewManipulationClient;
class mdmGManipulator;
class gtkGViewManipToolsetGui;
class ubiGraphicsOptionsForm;


// Class definition

typedef omnSimpleCallback<gtkGViewManipToolsetGui> ubiViewManipToolsetCB;

class SQTGAPI gtkGViewManipToolsetGui :
    public SAMToolsetGui,
    public omiSingleton<gtkGViewManipToolsetGui>
{

    Q_OBJECT

public:

    gtkGViewManipToolsetGui();

    ~gtkGViewManipToolsetGui();

    /// Returns a instance.
    static gtkGViewManipToolsetGui* getgtkGViewManipToolsetGui();

    /// Creates the toolset's menu items.
    void createMenuItems();

    /// Creates the toolsets's toolbar items.
    void createToolbarItems();

    /// Activates the toolset.
    virtual void activate();

    /// Deactivates the toolset.
    virtual void deactivate();

    void InstallCombinedRotateMode() { miCombinedRotateViewManip.InstallMe(); }
    void InstallCombinedPanMode() { miCombinedPanViewManip.InstallMe(); }
    void InstallCombinedZoomMode() { miCombinedZoomInOutViewManip.InstallMe(); }

    void InstallCombinedMovieRotateMode() { miCombinedMovieRotateViewManip.InstallMe(); }
    void InstallCombinedMoviePanMode() { miCombinedMoviePanViewManip.InstallMe(); }
    void InstallCombinedMovieZoomMode() { miCombinedMovieZoomInOutViewManip.InstallMe(); }
    void InstallCompassMode() { miCompassViewManip.InstallMe(); }
    
    static void zoomModeInstallCB(void* clientData, void* installer, omuPrimitive*& installData);
    static void vmModeTerminateCB(void* clientData, void* installer);
    static void compassModeTerminateCB(void* clientData, void* installer);

    void UninstallCombinedRotateMode();
    void UninstallCombinedPanMode();
    void UninstallCombinedZoomMode();
    void UninstallCombinedMovieRotateMode();
    void UninstallCombinedMoviePanMode();
    void UninstallCombinedMovieZoomMode();

    void registerViewManipClient(gtkGViewManipulationClient& client);
    const gtkGViewManipClientList& getViewManipClients() const
    {
        return viewManipClients;
    }
    void setCurrentViewManipClient(int clientIndex);
    void setCurrentViewManipClient(gtkGViewManipulationClient& client);
    const gtkGViewManipulationClient* getCurrentViewManipClient() const
    {
        return curViewManipClient;
    }
    gtkGViewManipulationClient* getCurrentViewManipClient()
    {
        return curViewManipClient;
    }

    void NotifyViewManipViewport(int vpId, bool modeBegan);
    /*
    void setCompassPopup(SAMMenu* pPopup)
    {
        if (compassDMClient) compassDMClient->SetPopup(pPopup);
    }
    int getCompassPopupVp()
    {
        return compassDMClient ? compassDMClient->GetPopupVp() : -1;
    }

    void showViewSpecifyDialog()
    {
        viewSpecifyForm.activate();
    }*/

public Q_SLOTS:
	void onCmdOpenGraphicsOptions();
	void onCmdResetView();
private:

    /// Undefined copy constructor (this class has no copy semantics).
    gtkGViewManipToolsetGui(const gtkGViewManipToolsetGui&);

    /// Undefined assignment operator (this class has no copy semantics).
    gtkGViewManipToolsetGui& operator=(const gtkGViewManipToolsetGui&);

	void ConfirmOpenGraphicsOptions(bool);
 
    mmgGRemoteModeInstaller  miCycle; // 1112
   
    mmgGRemoteModeInstaller  miCannedUser1; // 2984
    mmgGRemoteModeInstaller  miCannedUser2; // 3192
    mmgGRemoteModeInstaller  miCannedUser3; // 3400
    mmgGRemoteModeInstaller  miCannedUser4; // 3608

    SAMMenu* parent; // 3816, 477

    mmgGRemoteModeInstaller  miParallel; // 3824
    mmgGRemoteModeInstaller  miPerspective; // 4032

    mmgGRemoteModeInstaller  miSaveView; // 4240
    mmgGRemoteModeInstaller  miCombinedRotateViewManip; // 4448
    mmgGRemoteModeInstaller  miCombinedPanViewManip; // 4656
    mmgGRemoteModeInstaller  miCombinedZoomInOutViewManip; // 4864
    mmgGRemoteModeInstaller  miCombinedBoxZoomViewManip; // 5072
    mmgGRemoteModeInstaller  miCombinedMovieRotateViewManip; // 5280
    mmgGRemoteModeInstaller  miCombinedMoviePanViewManip; // 5488
    mmgGRemoteModeInstaller  miCombinedMovieZoomInOutViewManip; // 5696
    mmgGRemoteModeInstaller  miCompassViewManip; // 5904

    SAMToolButton* panBtn; // 6112, 764
    SAMToolButton* rotateBtn; // 6120, 765
    SAMToolButton* zoomBtn; // 6128, 766

    gtkGCustomViewForm* customViewForm; // 6136, 767
    // todo, gtkGViewSpecifyForm         viewSpecifyForm;
    // todo, gtkGToolsOptionsForm        toolsOptionsForm;

    mdmGManipulator* viewManip; // 6736, 842
    gtkGManipulatorEventHandler viewManipEH; // 6744, 843; 6752, 844
    gtkGViewManipulationClient* curViewManipClient; // 6760, 845
    gtkGViewManipClientList     viewManipClients; // 6768
    int                          curViewManipVpId; // 6800, 1700

	SAMMenu* viewPane;
    // todo, gtkGCompassDMClient* compassDMClient; // 6808, 851

	ubiViewManipToolsetCB* graphicsOptionsCB;
	ubiGraphicsOptionsForm* graphicsOptionsForm;
};


#endif  // gtkGViewManipToolsetGui_h